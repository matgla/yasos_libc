#!/bin/sh
# run.sh [LEVEL...]: the no-OS layer's tests (noos_tests.yc) on QEMU, at O0 O1
# O2 Os by default.  Apart from ../qemu_suite.sh because noos/ defines what the
# userspace libc defines too: here only noos/ is built, every symbol it defines
# renamed noos_*, and linked into a newlib program by tinycc's mps2-an505
# harness.  Output: ../build/noos/LEVEL/ (NOOS_BUILD).
set -e
here=$(cd "$(dirname "$0")" && pwd)
tests=$(dirname "$here")
libc=$(dirname "$tests")
tinycc=${TINYCC:-$libc/../../apps/yascc}
cc=${QEMU_CC:-$tinycc/armv8m-yasc}
harness=$tinycc/tests/ir_tests/qemu/mps2-an505
build=${NOOS_BUILD:-$tests/build/noos}
arch="-mcpu=cortex-m33 -mthumb -mfloat-abi=soft -fno-pic -mno-sb-relative-got"

[ $# -gt 0 ] || set -- O0 O1 O2 Os
for o in "$@"; do
  out=$build/$o
  mkdir -p "$out"
  objs=
  for f in malloc syscalls aeabi_mem; do
    # the flags of the kernel's build (build.zig, build/kernel_tcc.zig)
    "$cc" -ccompat -Wall -Werror $arch -$o -std=gnu11 -DYASLIBC_NOOS \
      -U_FORTIFY_SOURCE -fno-builtin -ffunction-sections -fdata-sections \
      -nostdinc -I"$libc/include" -I"$libc" -I"$tinycc/include" \
      -I"$libc/../../source/sys/include" -c "$libc/noos/$f.yc" -o "$out/$f.o"
    objs="$objs $out/$f.o"
  done
  # what they define, and what the test provides in the program's place
  {
    arm-none-eabi-nm -g --defined-only $objs | awk 'NF == 3 { print $3 }'
    printf '%s\n' errno __preinit_array_start \
      __preinit_array_end __init_array_start __init_array_end
  } | sort -u | awk '{ print $1 " noos_" $1 }' >"$out/redefine.txt"
  for obj in $objs; do
    arm-none-eabi-objcopy --redefine-syms="$out/redefine.txt" "$obj"
  done
  harness_cflags="-$o -D_DEFAULT_SOURCE -DLIBC_TESTS_QEMU"
  yasc_cflags=$(make -s --no-print-directory -C "$harness" CC="$cc" USE_NEWLIB_BUILD=0 \
    CCOMPAT= EXTRA_CFLAGS="$harness_cflags -Wall -Werror" \
    --eval 'print-cflags: ; @echo $(CFLAGS) $(TCC_FLAGS)' print-cflags)
  "$cc" $yasc_cflags -I"$tests" -c "$here/noos_tests.yc" -o "$out/noos_tests.o"
  rm -f "$out/noos_tests.elf"
  make -s -C "$harness" CC="$cc" USE_NEWLIB_BUILD=0 OUTPUT="$out" \
    TARGET="$out/noos_tests.elf" TEST_FILES="$tests/libc_tests_main.c $tests/qemu_shim.c" \
    EXTRA_CFLAGS="$harness_cflags -w" \
    EXTRA_OBJS="$out/noos_tests.o $objs" >"$out/build.log" 2>&1 || {
    grep -v '^GC:' "$out/build.log"
    echo "noos tests -$o: the test program did not build"
    exit 1
  }
  timeout "${QEMU_TIMEOUT:-60}" qemu-system-arm -machine mps2-an505 -nographic \
    -semihosting -kernel "$out/noos_tests.elf" </dev/null 2>&1 | tee "$out/run.log" || true
  if grep -q "PASSED" "$out/run.log" && ! grep -q "FAILED" "$out/run.log"; then
    echo "noos tests -$o: $(grep 'PASSED' "$out/run.log" | tail -1)"
  else
    echo "noos tests -$o: FAILED (log: $out/run.log)"
    exit 1
  fi
done
