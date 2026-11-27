CC ?= gcc
CFLAGS = -Wall -Werror -Wno-nonnull-compare -Ilibs $(ROOTFS_DEBUG_CFLAGS) -fPIC -pedantic -nostdlib -nostdinc -Iinclude -I../../source/sys/include -I../tinycc/include
CFLAGS += $(ROOTFS_OPT_CFLAGS)
# libc's own sources get no _FORTIFY_SOURCE: under -ccompat it would turn
# on tcc's call checks (-ffortify) in the functions those checks are about
CFLAGS += -U_FORTIFY_SOURCE
# nor do they get the C23-style const-keeping strto* macros of <stdlib.h>,
# for the same reason
CFLAGS += -D__YL_LIBC_SOURCE
LDFLAGS_STATIC = -nostdlib $(ROOTFS_DEBUG_CFLAGS) -L../tinycc
LDFLAGS = -shared -fPIC ${LDFLAGS_STATIC}
LDFLAGS_ELF = $(LDFLAGS) -rdynamic
EXTERNAL_LIBS =
ifeq ($(CC), armv8m-tcc)
CFLAGS += -DYASLIBC_ARM_SVC_TRIGGER
# RELRO: keep .rodata pure-const (pointer-bearing const objects go to the
# writable data segment) so it can be shared XIP across processes.
CFLAGS += -share-rodata
LDFLAGS_STATIC += -Wl,-Ttext=0x0
LDFLAGS += -larmv8m-libtcc1.a
# What runs from a shared copy in SRAM (libs/tinycc/docs/hot_text.md).
CFLAGS += -ffunction-sections
LDFLAGS += -Wl,--hot-text=hot_functions.txt
SRCS = arm/setjmp.S arm/vfork.S arm/call_with_got.S
LDFLAGS_ELF += -Wl,-oformat=elf32-littlearm -Wl,-Ttext=0x0
ARM_BUILD = y
EXTERNAL_LIBS += ../tinycc/armv8m-libtcc1.a
# The crt objects are linked into every program, not into libc.so, so their
# calls into libc (exit) are imports there. tcc decides which calls keep r9
# from the shared libraries installed when it compiles, and while libc itself
# is being built its own libc.so may not be installed yet: without this, exit
# is taken for a module-local call and every program link is refused.
CRT_CFLAGS = -fno-module-local-calls
# Each object's call graph and frames (<object>.ci, tinycc's -fcallgraph-info),
# gathered into build/libc.ci for tinycc's scripts/stack_usage.py: a
# program's worst stack path through libc.  Host-side data: not installed, so
# it never reaches a target image.  The objects are the same with and
# without it.  CALLGRAPH_INFO= turns it off.
CALLGRAPH_INFO ?= -fcallgraph-info=su
CFLAGS += $(CALLGRAPH_INFO)
else
CFLAGS += -Wno-pointer-arith -Wno-builtin-declaration-mismatch
LDFLAGS_STATIC += -Wl,--build-id=none -Wl,--no-eh-frame-hdr
endif


# Sources written in yasc are .yc files (slices, ownership, modules): tcc
# compiles a .yc as yasc whatever the flags say -- the -ccompat that
# build_rootfs.sh hands every libc compile included -- and only tinycc builds
# them, so the host unit tests' gcc build leaves them out.  Sorted with the C
# sources, so the objects keep their link order.
YASC_SRCS := $(wildcard *.yc)
SRCS += $(sort $(wildcard *.c) $(YASC_SRCS)) $(wildcard sys/*.c) $(wildcard arpa/*.c)
ifneq ($(ARM_BUILD),y)
SRCS := $(filter-out %.yc,$(SRCS))
endif

# yasc modules (`module NAME;`, tinycc docs/yasc_modules.md): sources among
# YASC_SRCS that export their interface instead of declaring it in a header.
# Listed so that a module comes after the modules it imports (`make headers`
# compiles them in this order).  Compiling one writes $(MODULES)/NAME.ymi
# (`a.b` -> a/b.ymi), which any yasc source here can `import`; the public C
# header include/NAME.h is written from the module by `make headers`
# (committed, as the yasc headers' C versions are).
MODULE_SRCS := stdint.yc byteswap.yc
MODULES = $(BUILD)/modules
# Modules whose public C header stays written by hand: tcc writes a module's
# header after preprocessing, for one target, and without macros, so a header
# that other compilers and targets read (gcc's x86_64 host build, clang) or
# that defines macros cannot come from its module.  `make headers-check`
# holds such a header to its module: the same typedef names, and both
# compile together (C11 lets a typedef be repeated only with the same type).
MODULE_KEEP_HEADERS := stdint.h

# Output directory. Overridable so a build for a *different* architecture does
# not land on top of this one: the host unit tests (tests/) invoke this Makefile
# with CC=gcc, and while that shared a single `build/` with the device rootfs
# build it silently mixed x86 objects into the ARM tree. The symptom is not a
# clean failure -- it is a rootfs that mostly works, which is far worse to
# debug than a link error.
BUILD ?= build


OBJS = $(patsubst %.yc,$(BUILD)/%.o,$(patsubst %.c,$(BUILD)/%.o,$(SRCS)))

# Two sources that give one object -- stdlib.c next to an umbrella module's
# stdlib.yc, both build/stdlib.o -- would leave one of them out of libc
# without a word: name them apart.
DUP_OBJS := $(sort $(foreach o,$(OBJS),$(if $(word 2,$(filter $(o),$(OBJS))),$(o))))
ifneq ($(DUP_OBJS),)
$(error two sources give one object: $(foreach o,$(DUP_OBJS),$(filter $(patsubst $(BUILD)/%.o,%.c,$(o)) $(patsubst $(BUILD)/%.o,%.yc,$(o)),$(SRCS)) -> $(o);) rename one)
endif

# Rebuild everything when any header changes.
#
# Bluntly, rather than with -MMD: this Makefile is driven by two different
# compilers (gcc for the host unit tests, armv8m-tcc for the rootfs) and a
# whole-libc rebuild costs seconds, so precision buys nothing and portability
# costs nothing. Without it, a change to a *type* -- `time_t` narrowing to
# `long`, say -- leaves objects behind that still use the old layout, and the
# result is not a link error but a libc whose `localtime` reads eight bytes out
# of a four-byte field. That failure surfaces as wrong dates in `ls -l`, half a
# system away from the header that caused it.
# The header rule below is the first rule in the file; without this it would be
# the default goal, and a plain `make` would build one object and stop.
.DEFAULT_GOAL := all

# The public headers are include/<header>.  The ones written in yasc
# (include/yasc/<header>, one source) and the C headers tinycc writes from
# them (include/<header>, committed: gcc, clang and the kernel read them as
# they are).  `make headers` after editing a yasc one; CI runs
# `make headers-check`.  tinycc docs/yasc_c_headers.md.
YASC_HEADERS := $(patsubst include/yasc/%,%,$(wildcard include/yasc/*.h) $(wildcard include/yasc/*/*.h) $(wildcard include/yasc/*/*/*.h))
# a cross this host runs (after build_rootfs.sh, ../tinycc/armv8m-tcc is the native ARM one)
YASC_TCC ?= $(firstword $(foreach c,../tinycc/bin/armv8m-tcc ../tinycc/armv8m-tcc,$(shell "$(c)" -v >/dev/null 2>&1 && echo "$(c)")))

headers: module-headers
	@test -n "$(YASC_TCC)" || { echo "no armv8m-tcc in ../tinycc or ../tinycc/bin (YASC_TCC=)"; exit 1; }
	@for h in $(YASC_HEADERS); do $(YASC_TCC) -yasc-c-header include/yasc/$$h -o include/$$h || exit 1; done
	@for h in $(filter-out $(MODULE_KEEP_HEADERS),$(MODULE_HEADERS)); do mkdir -p $$(dirname include/$$h) && cp $(MODULE_HDR_BUILD)/include/$$h include/$$h || exit 1; done

headers-check: module-headers
	@test -n "$(YASC_TCC)" || { echo "no armv8m-tcc in ../tinycc or ../tinycc/bin (YASC_TCC=)"; exit 1; }
	@mkdir -p $(BUILD); fail=0; for h in $(YASC_HEADERS); do \
	  $(YASC_TCC) -yasc-c-header include/yasc/$$h > $(BUILD)/.header-check.h || exit 1; \
	  cmp -s $(BUILD)/.header-check.h include/$$h || { echo "include/$$h is not what include/yasc/$$h gives: make headers"; fail=1; }; \
	done; rm -f $(BUILD)/.header-check.h; \
	for h in $(filter-out $(MODULE_KEEP_HEADERS),$(MODULE_HEADERS)); do \
	  cmp -s $(MODULE_HDR_BUILD)/include/$$h include/$$h || { echo "include/$$h is not what module $${h%.h} gives: make headers"; fail=1; }; \
	done; \
	for h in $(filter $(MODULE_KEEP_HEADERS),$(MODULE_HEADERS)); do \
	  gen=$(MODULE_HDR_BUILD)/include/$$h; \
	  $(TYPEDEF_NAMES) include/$$h | sort -u > $(MODULE_HDR_BUILD)/pub.names; \
	  $(TYPEDEF_NAMES) $$gen | sort -u > $(MODULE_HDR_BUILD)/mod.names; \
	  cmp -s $(MODULE_HDR_BUILD)/pub.names $(MODULE_HDR_BUILD)/mod.names || { \
	    echo "include/$$h and module $${h%.h} name different typedefs (<: header, >: module):"; \
	    diff $(MODULE_HDR_BUILD)/pub.names $(MODULE_HDR_BUILD)/mod.names; fail=1; }; \
	  printf '#include "%s"\n#include "%s"\n' $(CURDIR)/include/$$h $(CURDIR)/$$gen > $(MODULE_HDR_BUILD)/keep-check.c; \
	  $(YASC_TCC) -ccompat -nostdinc -Iinclude -I../tinycc/include -fsyntax-only $(MODULE_HDR_BUILD)/keep-check.c || { \
	    echo "include/$$h and module $${h%.h} give a typedef different types"; fail=1; }; \
	done; exit $$fail

# the names a header typedefs, one per line, sorted (both #ifdef arms count)
TYPEDEF_NAMES = sed -n 's/^typedef .*[ *]\([A-Za-z_][A-Za-z0-9_]*\);$$/\1/p'

# The modules' C headers (tcc -fmodule-header): each module compiled once more
# by YASC_TCC, in MODULE_SRCS order, into a directory of its own (the objects
# and interfaces there are thrown away).  The header of module `a.b` is
# include/a/b.h; the module's name is read from its source.
MODULE_HDR_BUILD = $(BUILD)/.module-headers
MODULE_NAMES = $(foreach s,$(MODULE_SRCS),$(shell sed -n 's/^module \([A-Za-z0-9_.]*\);.*/\1/p' $(s)))
MODULE_HEADERS = $(addsuffix .h,$(subst .,/,$(MODULE_NAMES)))
module-headers:
	@test -n "$(YASC_TCC)" || { echo "no armv8m-tcc in ../tinycc or ../tinycc/bin (YASC_TCC=)"; exit 1; }
	@rm -rf $(MODULE_HDR_BUILD); mkdir -p $(MODULE_HDR_BUILD)
	@for s in $(MODULE_SRCS); do \
	  $(YASC_TCC) $(filter-out $(CALLGRAPH_INFO),$(CFLAGS)) -fmodule-dir=$(MODULE_HDR_BUILD) \
	    -fmodule-header=$(MODULE_HDR_BUILD)/include -c $$s -o $(MODULE_HDR_BUILD)/$$(basename $${s%.yc}).o || exit 1; \
	done

.PHONY: headers headers-check module-headers

HEADERS := $(wildcard include/*.h include/*/*.h include/*/*/*.h include/*/*/*/*.h) \
           $(wildcard internal/*.h arm/*.h libs/*.h)
$(filter %.o, $(OBJS)): $(HEADERS)

TARGET_SHARED = $(BUILD)/libc.so
TARGET_STATIC = $(BUILD)/libc.a
TARGET_CI = $(if $(and $(ARM_BUILD),$(CALLGRAPH_INFO)),$(BUILD)/libc.ci)

PREFIX ?= /usr/local
LIBDIR ?= $(PREFIX)/lib
INCLUDEDIR ?= $(PREFIX)/include

# Rules
all: $(TARGET_SHARED) $(TARGET_STATIC) $(TARGET_SHARED).elf $(TARGET_CI)

prepare:
	mkdir -p $(BUILD)
	mkdir -p $(MODULES)
	mkdir -p $(BUILD)/arm
	mkdir -p $(BUILD)/sys
	mkdir -p $(BUILD)/arpa

$(BUILD)/%.o: %.c | prepare
	$(CC) $(CFLAGS) -c $< -o $@

# The yasc sources: tcc builds a .yc in its safe default (every check, unsafe C
# an error) even under the -ccompat build_rootfs.sh hands every libc compile.
# Same code as under -ccompat; only the checks are added.
#
# They also find and write the modules' interfaces in $(MODULES).  -MD lists
# every interface a compile read (imports of imports too), so a changed
# interface rebuilds its importers -- and only a change: tcc rewrites a .ymi
# only when its bytes differ.  Only the interfaces are kept from it, each
# with an empty rule of its own (tcc has no -MP), so a module taken away
# does not stop the build; headers are covered by $(HEADERS) below.
YASC_CFLAGS = $(CFLAGS) -fmodule-dir=$(MODULES)
$(BUILD)/%.o: %.yc | prepare
	$(CC) $(YASC_CFLAGS) -c $< -o $@ -MD -MF $(BUILD)/$*.d.tmp
	@awk -v o=$@ '{ for (i = 1; i <= NF; i++) if ($$i ~ /\.ymi$$/) y[$$i] } \
	  END { for (f in y) print o ": " f "\n" f ":" }' $(BUILD)/$*.d.tmp > $(BUILD)/$*.d && rm -f $(BUILD)/$*.d.tmp

# Build order from the sources (tcc -fmodule-deps prints "module NAME" and
# "import NAME" without compiling anything): a module's interface comes with
# its object, and an importer's object needs the interface first.
#   module a.b  ->  $(MODULES)/a/b.ymi: $(BUILD)/x.o ;
#   import a.b  ->  $(BUILD)/y.o: $(MODULES)/a/b.ymi
$(BUILD)/%.mdep: %.yc | prepare
	$(CC) $(YASC_CFLAGS) -fmodule-deps $< | awk -v o=$(BUILD)/$*.o -v m=$(MODULES) \
	  '{ i = $$2; gsub(/\./, "/", i); i = m "/" i ".ymi" } \
	   $$1 == "module" { print i ": " o " ;" } $$1 == "import" { print o ": " i }' > $@

ifeq ($(ARM_BUILD),y)
ifeq ($(filter clean headers headers-check module-headers,$(MAKECMDGOALS)),)
include $(patsubst %.yc,$(BUILD)/%.mdep,$(YASC_SRCS))
-include $(patsubst %.yc,$(BUILD)/%.d,$(YASC_SRCS))
endif
endif

$(TARGET_SHARED): $(OBJS)
	$(CC) $^ -o $@ $(LDFLAGS)

$(TARGET_SHARED).elf: $(OBJS)
	$(CC) $^ -o $@ $(LDFLAGS_ELF)

$(TARGET_STATIC): $(OBJS)
	ar rcs $@ $^ $(EXTERNAL_LIBS)

# one `object NAME` section per member, as tinycc's armv8m-libtcc1.ci
$(BUILD)/libc.ci: $(OBJS)
	for o in $(patsubst %.o,%.ci,$(filter %.o,$(OBJS))); do m=$${o#$(BUILD)/}; echo "object $${m%.ci}.o"; cat $$o; done > $@

$(BUILD)/arm/crt1.o $(BUILD)/arm/crti.o $(BUILD)/arm/crtn.o: $(HEADERS)

$(BUILD)/arm/crt1.o: arm/crt1.c | prepare
	${CC} $(CFLAGS) $(CRT_CFLAGS) -c $< -o $@

$(BUILD)/arm/crti.o: arm/crti.c | prepare
	$(CC) $(CFLAGS) $(CRT_CFLAGS) -c $< -o $@

$(BUILD)/arm/crtn.o: arm/crtn.c | prepare
	$(CC) $(CFLAGS) $(CRT_CFLAGS) -c $< -o $@


install: $(TARGET_SHARED) $(TARGET_STATIC) $(BUILD)/arm/crt1.o $(BUILD)/arm/crti.o $(BUILD)/arm/crtn.o
	mkdir -p $(LIBDIR)
	mkdir -p $(INCLUDEDIR)
	cp $(TARGET_SHARED) $(LIBDIR)
	cp $(TARGET_STATIC) $(LIBDIR)
	cp $(BUILD)/arm/crt1.o $(LIBDIR)
	cp $(BUILD)/arm/crti.o $(LIBDIR)
	cp $(BUILD)/arm/crtn.o $(LIBDIR)
	cp -r include/. $(INCLUDEDIR)
	cp ../tinycc/include/*.h $(INCLUDEDIR)
	# the modules' interfaces next to the headers (`import stdint;` finds
	# /usr/include/stdint.ymi as <stdint.h> is found: tcc looks for them in
	# the system include directories too)
	cp -r $(MODULES)/. $(INCLUDEDIR)

clean:
	rm -rf build

test:
	$(MAKE) -C tests

build_tests:
	$(MAKE) -C tests build_tests
