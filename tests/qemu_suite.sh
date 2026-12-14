#!/bin/sh
# qemu_suite.sh LEVEL (O0, O1, O2, Os): libc's unit tests on QEMU, run by
# `make qemu` (tests/Makefile sets the environment below).
#
# The whole libc is compiled by tcc at -LEVEL as the rootfs builds it (-ccompat,
# the .yc sources in tcc's safe default), but bare metal (-fno-pic) and without
# YASLIBC_ARM_SVC_TRIGGER: trigger_supervisor_call stays external, and
# syscalls_stub.c's fake answers it, as in the host suite.  Every symbol libc
# defines is renamed sut_* in every object (definitions and references), and
# every *_tests.c and *_tests.yc is linked with it into one newlib program by tinycc's
# mps2-an505 harness.  Output and logs: $QEMU_BUILD/LEVEL/.
#
# Environment: QEMU_CC TINYCC YASOS_SYS_INCLUDE QEMU_BUILD QEMU_HARNESS
# QEMU_MACHINE QEMU_ARCH QEMU_TIMEOUT QEMU_NEWLIB_BUILD MODULE_SRCS, QEMU_SKIP (tests
# left out) and QEMU_LIBC_HEADERS (tests built against libc's headers), as
# file names.

set -e
o=$1
here=$(cd "$(dirname "$0")" && pwd)
libc=$(dirname "$here")
out=$QEMU_BUILD/$o
mkdir -p "$out/libc"

cflags="-Wall -Werror -Wno-nonnull-compare -I$libc/libs -pedantic -nostdlib -nostdinc -I$libc/include \
-I$YASOS_SYS_INCLUDE -I$TINYCC/include -U_FORTIFY_SOURCE -D__YL_LIBC_SOURCE -ffunction-sections $QEMU_ARCH -$o"

: >"$out/libc.log"

# compile WHAT TCC-ARGS...: one tcc compile, its output in libc.log.  On a
# failure the compile runs again with stderr on the terminal when it is one,
# so tcc's -fdiagnostics-color=auto colours it and shows the caret (the log
# stays plain); otherwise the log is printed.
compile() {
  what=$1
  shift
  "$QEMU_CC" "$@" >>"$out/libc.log" 2>&1 && return 0
  if [ -t 2 ]; then
    "$QEMU_CC" "$@" || true
  else
    cat "$out/libc.log"
  fi
  echo "qemu libc tests -$o: $what did not build"
  exit 1
}

# The modules' interfaces go to $out/modules; a compile builds any it imports
# that is missing (tinycc docs/yasc_modules.md "Interfaces built on demand"),
# so no order is needed.
mkdir -p "$out/modules"

srcs=
for rel in $MODULE_SRCS; do
  srcs="$srcs $libc/$rel"
done
# arm/setjmp.yc: <setjmp.h>'s functions, the one assembly source tested here
for src in "$libc"/*.c "$libc"/*.yc "$libc"/sys/*.c "$libc"/arpa/*.c "$libc"/stdio/*.c "$libc"/stdio/*.yc \
  "$libc"/arm/setjmp.yc; do
  [ -f "$src" ] || continue # a glob that matched nothing stays as written
  case " $MODULE_SRCS " in
    *" ${src#"$libc"/} "*) ;;
    *) srcs="$srcs $src" ;;
  esac
done
# a module next to a C source of its name is that source's header (../Makefile)
all=$srcs
srcs=
for src in $all; do
  case $src in
    *.yc) [ -f "${src%.yc}.c" ] && continue ;;
  esac
  srcs="$srcs $src"
done

# A header-only module compiles no object above: write its interface here, or a
# test that includes its header takes the one installed in the rootfs, which may
# be another compiler's.
for rel in $MODULE_SRCS; do
  src=$libc/$rel
  [ -f "${src%.yc}.c" ] || continue
  compile "libc ($rel interface)" -ccompat -fmodule-dir="$out/modules" $cflags -fmodule-interface -c "$src" \
    -o "$out/interface.o"
done

objs=
for src in $srcs; do
  rel=${src#"$libc"/}
  obj=$out/libc/$(echo "$rel" | tr / _ | sed 's/\.y*c$/.o/; s/\.S$/.o/')
  # -ccompat for all: a .yc is yasc whatever the flags say, as in the rootfs
  # setjmp.yc with its FPU part, as the boards with an FPU build it (the
  # harness's boot enables the FPU; nothing else here touches it)
  fpu=
  case $rel in arm/setjmp.yc) fpu="-mfloat-abi=softfp -mfpu=fpv5-sp-d16" ;; esac
  compile "libc ($rel)" -ccompat -fmodule-dir="$out/modules" $cflags $fpu -c "$src" -o "$obj"
  objs="$objs $obj"
done

arm-none-eabi-nm -g --defined-only $objs | awk 'NF == 3 { print $3 " sut_" $3 }' | sort -u >"$out/redefine.txt"
for obj in $objs; do
  arm-none-eabi-objcopy --redefine-syms="$out/redefine.txt" "$obj"
done
rm -f "$out/libc_sut.a"
arm-none-eabi-ar rcs "$out/libc_sut.a" $objs

# The tests build against newlib's headers, plus the few of libc's that newlib
# does not have: sys/_attrs.h (libc's headers reach for it), sys/mman.h (the
# tests' "host" mmap, qemu_shim.c), and libc's system call interface,
# private/internal (__syscall.h, its parts and the syscall count) with
# sys/perf.h, whose records it uses (syscalls_stub.h reaches the same files by
# a relative path, and an include guard only folds the two when both are this
# tree's) -- from this tree, not the copies the cross finds installed in the
# rootfs.
mkdir -p "$out/inc/sys" "$out/inc/private"
for h in sys/_attrs.h sys/mman.h sys/perf.h private/internal; do
  ln -sfn "$libc/include/$h" "$out/inc/$h"
done

harness_cflags="-$o -D_DEFAULT_SOURCE -DLIBC_TESTS_QEMU -I$out/inc"

# The tests written in yasc (NAME_tests.yc): tcc's safe default, every warning
# an error -- with
# the harness's own flags otherwise, which it prints (no "Entering directory"
# lines: a make -C above puts w in MAKEFLAGS, and they would become files).
yasc_cflags=$(make -s --no-print-directory -C "$QEMU_HARNESS" CC="$QEMU_CC" USE_NEWLIB_BUILD="$QEMU_NEWLIB_BUILD" \
  CCOMPAT= EXTRA_CFLAGS="$harness_cflags -Wall -Werror" \
  --eval 'print-cflags: ; @echo $(CFLAGS) $(TCC_FLAGS)' print-cflags)

# Tests whose types must be libc's (struct rlimit: newlib has none) build
# against libc's headers instead, here; the rest go to the harness.
tests=
own=
for t in "$here"/*_tests.yc; do
  b=$(basename "$t")
  case " $QEMU_SKIP " in
    *" $b "*) continue ;;
  esac
  # -fmodule-dir: a libc header that is a module's (sys/mman.h) imports it
  # These name types that their libc module takes from another (netdb.yc:
  # socklen_t; langinfo.yc: nl_item, locale_t), which only libc's own headers
  # give: built against those.  complex_tests.yc: newlib's <complex.h> has no
  # CMPLX; iso646_bool_tests.yc: libc's <stdbool.h>; ftw_tests.yc:
  # libc's struct stat and <ftw.h>; inttypes_tests.yc: libc's PRI*/SCN* (utest.h
  # includes <inttypes.h>, newlib's would define them first); ndbm_tests.yc:
  # datum/DBM are libc's shapes, <ndbm.h> includes <sys/types.h> and the
  # headers its mode_t spelling needs; poll_tests.yc: ppoll's struct timespec
  # and sigset_t come from libc's sys/_time.h through <poll.h>, and newlib's
  # <time.h> defines CLOCK_REALTIME as a plain macro, which only clashes with
  # that module's constexpr; pthread_tests.yc: libc's pthread types and
  # constants; sched_tests.yc: struct sched_param, struct timespec and the
  # SCHED_* constants are libc's <sched.h>, newlib has its own without them;
  # semaphore_tests.yc: struct timespec and SEM_FAILED are libc's <semaphore.h>'s;
  # search_tests.yc: ENTRY, ACTION and VISIT are libc's <search.h>'s;
  # spawn_tests.yc: the posix_spawn types are libc's <spawn.h>'s; uchar_tests.yc:
  # libc's <uchar.h> and its mbstate_t
  # utmpx_tests.yc: struct utmpx and its constants are libc's <utmpx.h>'s
  # utime_tests.yc: struct utimbuf is over libc's time_t (<utime.h>)
  # netinet_in_tests.yc, arpa_inet_tests.yc: newlib has no <netinet/in.h>, nor an
  # <arpa/inet.h>
  # time_tests.yc: struct tm, struct itimerspec and CLOCK_* are libc's <time.h>'s
  inc=
  case $b in
    netdb_tests.yc | langinfo_tests.yc | complex_tests.yc | iso646_bool_tests.yc | ftw_tests.yc | \
      inttypes_tests.yc | ndbm_tests.yc | poll_tests.yc | pthread_tests.yc | \
      sched_tests.yc | semaphore_tests.yc | search_tests.yc | spawn_tests.yc | stdint_tests.yc | \
      threads_tests.yc | uchar_tests.yc | utmpx_tests.yc | utime_tests.yc | time_tests.yc | \
      netinet_in_tests.yc | arpa_inet_tests.yc | sys_*_tests.yc) inc="-I$libc/include" ;;
  esac
  # setjmp_tests.yc names s16-s31 and FPSCR in its asm: built for the FPU that
  # arm/setjmp.yc above saves
  fpu=
  case $b in setjmp_tests.yc) fpu="-mfloat-abi=softfp -mfpu=fpv5-sp-d16" ;; esac
  compile "$b (yasc)" $inc $yasc_cflags $fpu -fmodule-dir="$out/modules" -c "$t" -o "$out/${b%.yc}.o"
  own="$own $out/${b%.yc}.o"
done
for t in "$here"/*_tests.c; do
  b=$(basename "$t")
  case " $QEMU_SKIP " in
    *" $b "*) continue ;;
  esac
  case " $QEMU_LIBC_HEADERS " in
    *" $b "*)
      compile "$b" -ccompat -w -DLIBC_TESTS_QEMU -nostdlib -nostdinc -I"$libc/include" -I"$YASOS_SYS_INCLUDE" -I"$TINYCC/include" \
        -ffunction-sections $QEMU_ARCH -$o -c "$t" -o "$out/${b%.c}.o"
      own="$own $out/${b%.c}.o"
      ;;
    *) tests="$tests $t" ;;
  esac
done

rm -f "$out/libc_tests.elf"
if ! make -s -C "$QEMU_HARNESS" CC="$QEMU_CC" USE_NEWLIB_BUILD="$QEMU_NEWLIB_BUILD" OUTPUT="$out" \
  TARGET="$out/libc_tests.elf" \
  TEST_FILES="$tests $here/libc_tests_main.c $here/syscalls_stub.c $here/qemu_shim.c" \
  EXTRA_CFLAGS="$harness_cflags -w" EXTRA_OBJS="$own $out/libc_sut.a" >"$out/build.log" 2>&1; then
  grep -v '^GC:' "$out/build.log"
  echo "qemu libc tests -$o: the test program did not build"
  exit 1
fi

# utest's output streams as it runs (gtest-style [ RUN ] / [ OK ] lines), and
# is kept in run.log
echo "qemu libc tests -$o: running"
[ -z "$QEMU_SKIP" ] || echo "qemu libc tests -$o: skipped $QEMU_SKIP"
timeout "$QEMU_TIMEOUT" qemu-system-arm -machine "$QEMU_MACHINE" -nographic -semihosting \
  -kernel "$out/libc_tests.elf" </dev/null 2>&1 | tee "$out/run.log" || true
if grep -q "PASSED" "$out/run.log" && ! grep -q "FAILED" "$out/run.log"; then
  echo "qemu libc tests -$o: $(grep 'PASSED' "$out/run.log" | tail -1)"
else
  echo "qemu libc tests -$o: FAILED (log: $out/run.log)"
  exit 1
fi
