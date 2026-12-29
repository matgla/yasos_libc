CC ?= gcc
CFLAGS = -Wall -Werror -Wno-nonnull-compare -Ilibs $(ROOTFS_DEBUG_CFLAGS) -fPIC -pedantic -nostdlib -nostdinc -Iinclude -I../../source/sys/include -I../../apps/yascc/include
CFLAGS += $(ROOTFS_OPT_CFLAGS)
# libc's own sources get no _FORTIFY_SOURCE: under -ccompat it would turn
# on tcc's call checks (-ffortify) in the functions those checks are about
CFLAGS += -U_FORTIFY_SOURCE
# nor do they get the C23-style const-keeping strto* macros of <stdlib.h>,
# for the same reason
CFLAGS += -D__YL_LIBC_SOURCE
LDFLAGS_STATIC = -nostdlib $(ROOTFS_DEBUG_CFLAGS) -L../../apps/yascc
LDFLAGS = -shared -fPIC ${LDFLAGS_STATIC}
LDFLAGS_ELF = $(LDFLAGS) -rdynamic
EXTERNAL_LIBS =
ifeq ($(CC), armv8m-yasc)
CFLAGS += -DYASLIBC_ARM_SVC_TRIGGER
# RELRO: keep .rodata pure-const (pointer-bearing const objects go to the
# writable data segment) so it can be shared XIP across processes.
CFLAGS += -share-rodata
LDFLAGS_STATIC += -Wl,-Ttext=0x0
LDFLAGS += -larmv8m-libtcc1.a
# What runs from a shared copy in SRAM (apps/yascc/docs/hot_text.md).
CFLAGS += -ffunction-sections
LDFLAGS += -Wl,--hot-text=hot_functions.txt
SRCS = arm/setjmp.yc arm/vfork.yc arm/call_with_got.yc
LDFLAGS_ELF += -Wl,-oformat=elf32-littlearm -Wl,-Ttext=0x0
ARM_BUILD = y
EXTERNAL_LIBS += ../../apps/yascc/armv8m-libtcc1.a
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
# sources, so the objects keep their link order.  An umbrella module's parts
# live in a directory named after it (stdio/, stdlib/, sys/).
SUBDIRS := internal internal/syscall stdio stdlib string sys arpa net netinet unistd math_runtime time pthread threads wchar
YASC_SRCS := $(wildcard *.yc) $(foreach d,$(SUBDIRS),$(wildcard $(d)/*.yc))
SRCS += $(sort $(wildcard *.c) $(wildcard *.yc))
SRCS += $(foreach d,$(SUBDIRS),$(sort $(wildcard $(d)/*.c) $(wildcard $(d)/*.yc)))
# A module next to a C source of the same name (sys/stat.yc, sys/stat.c) is
# that source's header only: its declarations, no code.  The C source is the
# object.
SRCS := $(filter-out $(patsubst %.c,%.yc,$(filter %.c,$(SRCS))),$(SRCS))
ifneq ($(ARM_BUILD),y)
SRCS := $(filter-out %.yc,$(SRCS))
endif

# yasc modules (`module NAME;`, tinycc docs/yasc_modules.md): any .yc source
# whose first code directive is `module NAME;` is a module.  Auto-detected from
# the .yc wildcard and topologically sorted by their import graph (scripts/module_
# order.sh uses tcc -fmodule-deps, no compilation).  A module's compile writes
# $(MODULES)/NAME.ymi (`a.b` -> a/b.ymi), which any yasc source here can `import`.
# The public C header include/NAME.h is written from the module by `make headers`
# (committed).  A part of an umbrella -- `stdio.scanf` of `stdio`, source stdio/
# scanf.yc -- has no header of its own: the umbrella's holds it.
#
# A module without an `export public { ... }` block (its exports in `export
# private { ... }` or plain `export { ... }`) has no public C header: tcc
# writes that module's header into the `private/` subdirectory of the
# -fmodule-header= tree, named __NAME.h (module `a.b` goes to
# include/private/a/__b.h).  A module with both blocks gets both headers: the
# public block's installed one, and the private block's internal one, which
# includes it.  An importer's header says <private/a/__b.h>, so
# the one -I include reaches it together with the public ones.  Other modules may
# still import it or include that header; it is just not part of the installed
# API surface.  The build never reads the sources for the word.
MODULES = $(BUILD)/modules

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
# compilers (gcc for the host unit tests, armv8m-yasc for the rootfs) and a
# whole-libc rebuild costs seconds, so precision buys nothing and portability
# costs nothing. Without it, a change to a *type* -- `time_t` narrowing to
# `long`, say -- leaves objects behind that still use the old layout, and the
# result is not a link error but a libc whose `localtime` reads eight bytes out
# of a four-byte field. That failure surfaces as wrong dates in `ls -l`, half a
# system away from the header that caused it.
# The header rule below is the first rule in the file; without this it would be
# the default goal, and a plain `make` would build one object and stop.
.DEFAULT_GOAL := all

# The public headers are include/<header>, committed: gcc, clang and the
# kernel read them as they are.  tinycc writes every one of them from its
# module (below): `make headers` after editing a module, CI runs `make
# headers-check`, which also refuses a header no module writes.
# a cross this host runs (after build_rootfs.sh, ../../apps/yascc/armv8m-yasc is the
# native ARM one): the newest of the two copies.  They are meant to be the same
# build; an old copy speaks an old interface format, which the newer one
# rebuilds on the way.
YASC_TCC ?= $(shell ls -t ../../apps/yascc/bin/armv8m-yasc ../../apps/yascc/armv8m-yasc 2>/dev/null | head -n 1)

# yasc modules: any .yc file whose first code line is `module NAME`.  They
# need no order: a compile that imports a module whose interface is missing or
# older than its source builds that interface first, from the source next to it
# (tinycc docs/yasc_modules.md "Interfaces built on demand"), and modules whose
# bodies import each other build too ("Cycles").
YASC_ALL := $(sort $(wildcard *.yc) $(wildcard */*.yc) $(wildcard */*/*.yc))
MODULE_SRCS := $(foreach s,$(YASC_ALL),$(if $(shell grep -q '^module ' $(s) && echo y),$(s)))

headers: module-headers
	@test -n "$(YASC_TCC)" || { echo "no armv8m-yasc in ../../apps/yascc or ../../apps/yascc/bin (YASC_TCC=)"; exit 1; }
	@for f in $(MODULE_HDR_GLOBS); do \
	  [ -f "$$f" ] || continue; \
	  n=$${f#$(MODULE_HDR_BUILD)/include/}; \
	  echo "module-header: $$n -> include/$$n"; \
	  mkdir -p `dirname "include/$$n"` && cp "$$f" "include/$$n" || exit 1; \
	 done

headers-check: module-headers
	@test -n "$(YASC_TCC)" || { echo "no armv8m-yasc in ../../apps/yascc or ../../apps/yascc/bin (YASC_TCC=)"; exit 1; }
	@fail=0; for f in $(MODULE_HDR_GLOBS); do \
	  [ -f "$$f" ] || continue; \
	  n=$${f#$(MODULE_HDR_BUILD)/include/}; \
	  cmp -s "$$f" include/$$n || { echo "include/$$n is not what its module gives: make headers"; fail=1; }; \
	 done; \
	for h in `cd include && find . -name '*.h' | sed 's|^\./||'`; do \
	  [ -f $(MODULE_HDR_BUILD)/include/$$h ] || { echo "include/$$h: no module writes it"; fail=1; }; \
	done; exit $$fail

# The modules' C headers (tcc -fmodule-header): each module's interface built
# here by YASC_TCC with -fmodule-interface (read to the end of its export
# section, no object), in any order -- an import whose interface is missing is
# built on the way.  The interfaces go to $(MODULES), the build's own.  A
# module that does not build is reported with its diagnostics.
# The header of module `a.b` is include/a/b.h for its `export public { ... }`; for a
# private one (only `export private { ... }`, or `export { ... }`), and for the
# private block of a module with both, tcc writes it into the `private/` subdirectory
# of the same tree, named __b.h: include/private/a/__b.h.  An importer says
# <private/a/__b.h>, so the -I include every consumer already has finds it.
MODULE_HDR_BUILD := $(BUILD)/.module-headers
MODULE_HDR_GLOBS := $(MODULE_HDR_BUILD)/include/*.h \
              $(MODULE_HDR_BUILD)/include/*/*.h \
              $(MODULE_HDR_BUILD)/include/*/*/*.h \
              $(MODULE_HDR_BUILD)/include/*/*/*/*.h
MODULE_NAMES := $(foreach s,$(MODULE_SRCS),$(shell sed -n 's/^module \([A-Za-z0-9_.]*\)\( export\|;\).*/\1/p' $(s)))
# the parts (U.x of a module U listed too) get no header: U's holds them
MODULE_PARTS := $(foreach n,$(MODULE_NAMES),$(foreach u,$(MODULE_NAMES),$(if $(filter $(u).%,$(n)),$(n))))
MODULE_HEADERS := $(addsuffix .h,$(subst .,/,$(filter-out $(MODULE_PARTS),$(MODULE_NAMES))))
# Which headers are internal is tcc's decision (from the export blocks): the
# rules above walk whatever its -fmodule-header= output holds, nothing here
# reads the sources for the word.
module-headers:
	@test -n "$(YASC_TCC)" || { echo "no armv8m-yasc in ../../apps/yascc or ../../apps/yascc/bin (YASC_TCC=)"; exit 1; }
	@rm -rf $(MODULE_HDR_BUILD); mkdir -p $(MODULE_HDR_BUILD) $(MODULE_HDR_BUILD)/include
	@fail=0; for s in $(MODULE_SRCS); do \
	  if $(YASC_TCC) $(filter-out $(CALLGRAPH_INFO),$(CFLAGS)) -fmodule-dir=$(MODULES) \
	    -fmodule-header=$(MODULE_HDR_BUILD)/include -fmodule-interface -c $$s -o $(MODULE_HDR_BUILD)/unused.o; then \
	    echo "module: $$s"; \
	  else echo "module-failed: $$s"; fail=1; fi; \
	done; exit $$fail

module-sources:
	@echo $(MODULE_SRCS)

# Every module's interface in $(MODULES): `make install` puts them next to the
# headers, whose yasc arm imports them -- also those of modules no libc source
# imports.
interfaces: | prepare
	@for s in $(MODULE_SRCS); do \
	  $(CC) $(filter-out $(CALLGRAPH_INFO),$(YASC_CFLAGS)) -fmodule-interface -c $$s \
	    -o $(BUILD)/.interface.o || exit 1; \
	done

.PHONY: headers headers-check module-headers module-sources interfaces

HEADERS := $(wildcard include/*.h include/*/*.h include/*/*/*.h include/*/*/*/*.h) \
           $(wildcard internal/*.h arm/*.h libs/*.h)
$(filter %.o, $(OBJS)): $(HEADERS)

TARGET_SHARED = $(BUILD)/libc.so
TARGET_STATIC = $(BUILD)/libc.a
TARGET_CI = $(if $(and $(ARM_BUILD),$(CALLGRAPH_INFO)),$(BUILD)/libc.ci)

# Generated headers are a prerequisite of the ARM build: if a module or yasc
# header changed, the C header must be regenerated before any object that
# #includes it is compiled.  The host (gcc) build does not run YASC_TCC.
HEADERS_GOAL = $(if $(ARM_BUILD),headers)

PREFIX ?= /usr/local
LIBDIR ?= $(PREFIX)/lib
INCLUDEDIR ?= $(PREFIX)/include

# Rules
all: $(TARGET_SHARED) $(TARGET_STATIC) $(TARGET_SHARED).elf $(TARGET_CI) $(if $(ARM_BUILD),interfaces)

prepare:
	mkdir -p $(BUILD)
	mkdir -p $(MODULES)
	mkdir -p $(BUILD)/arm
	mkdir -p $(BUILD)/sys
	mkdir -p $(BUILD)/arpa
	mkdir -p $(sort $(dir $(OBJS)))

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

ifeq ($(ARM_BUILD),y)
ifeq ($(filter clean headers headers-check module-headers,$(MAKECMDGOALS)),)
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

# crt1 imports modules; arm/ holds none of their sources, which -I. finds
CRT_YASC_CFLAGS = $(YASC_CFLAGS) -I. $(CRT_CFLAGS)

$(BUILD)/arm/crt1.o: arm/crt1.yc | prepare
	$(CC) $(CRT_YASC_CFLAGS) -c $< -o $@

$(BUILD)/arm/crti.o: arm/crti.yc | prepare
	$(CC) $(CRT_YASC_CFLAGS) -c $< -o $@

$(BUILD)/arm/crtn.o: arm/crtn.yc | prepare
	$(CC) $(CRT_YASC_CFLAGS) -c $< -o $@


install: $(TARGET_SHARED) $(TARGET_STATIC) $(BUILD)/arm/crt1.o $(BUILD)/arm/crti.o $(BUILD)/arm/crtn.o
	mkdir -p $(LIBDIR)
	mkdir -p $(INCLUDEDIR)
	cp $(TARGET_SHARED) $(LIBDIR)
	cp $(TARGET_STATIC) $(LIBDIR)
	cp $(BUILD)/arm/crt1.o $(LIBDIR)
	cp $(BUILD)/arm/crti.o $(LIBDIR)
	cp $(BUILD)/arm/crtn.o $(LIBDIR)
	# tcc's headers first: where both have one (limits.h, stdalign.h), the
	# libc's -- a module's, whose constants another <limits.h> may not
	# #undef -- is the one programs read
	cp ../../apps/yascc/include/*.h $(INCLUDEDIR)
	cp -r include/. $(INCLUDEDIR)
	# tcc's headers are modules too: their sources, and the interfaces tcc's
	# make built (the others are built on import, from the sources)
	cp ../../apps/yascc/include/*.yc $(wildcard ../../apps/yascc/include/*.ymi) $(INCLUDEDIR)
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
