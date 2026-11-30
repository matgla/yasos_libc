// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

extern char **environ;

/* Struct appended to .data by the YAFF linker (tcc_yaff_prepare_init_fini).
 * Layout:
 * [init_count:u32][fini_count:u32][init_func_ptrs...][fini_func_ptrs...]
 * Accessed via a single LOCAL symbol through a GOT local relocation.
 * Declared weak so that ELF-format builds (which skip the YAFF linker
 * step) link without error — the pointer resolves to NULL/0. */
extern unsigned int __yaff_initfini[] __attribute__((weak));
extern void *__yasos_fini_table;
extern void *__yasos_fini_got;

/* Declared with the three-argument form POSIX allows and glibc uses. A main()
 * written with two parameters still works -- the caller cleans up under AAPCS,
 * so the extra argument is simply ignored -- but one written with three (which
 * is how the Zig compiler's C output declares it) gets a real environment
 * instead of whatever register r2 happened to hold. */
int main(int argc, char *argv[], char *envp[]);

/* libs/tinycc/lib/ssp.c (libtcc1.a): tcc -fstack-protector's guard, mixed
   before anything runs (__stack_chk_init) */
#include "../internal/compiler_rt.h"

/* Pure-assembly _start: capture R9 (GOT base) into R2 before any
 * GOT-relative C code runs, then tail-call __crt1_main. */
__attribute__((naked, used))
void _start(void) {
  __asm__ volatile(
    ".syntax unified\n"
    "mov r2, r9\n"
    "b __crt1_main\n"
  );
}

void __crt1_main(int argc, char *argv[], void *r9_value) {
  /* The kernel lays out argv and envp contiguously (SysV convention):
   *   [ argv0 .. argv(argc-1), NULL, env0 .. env(envc-1), NULL ]
   * so the environment array starts right after argv's NULL terminator.
   * A trailing NULL is always present (empty env => environ points at it),
   * making this valid regardless of environment size. */
  environ = (char **)&argv[argc + 1];

  __yasos_fini_got = r9_value;

  /* before the first protected frame: a constructor's */
  __stack_chk_init(argv);

  if (__yaff_initfini) {
    unsigned int init_count = __yaff_initfini[0];
    void (**init_funcs)(void) = (void (**)(void))&__yaff_initfini[2];

    /* Run constructors (forward order) */
    for (unsigned int i = 0; i < init_count; i++) {
      init_funcs[i]();
    }
  }

  __yasos_fini_table = __yaff_initfini;

  int ret = main(argc, argv, environ);
  exit(ret);
}
