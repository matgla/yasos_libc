// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>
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

/* The compiler's runtime entry points: what a compiler calls on its own for
 * -fstack-protector and -fsanitize=undefined, and a program never names.
 * Both halves are the compiler's: tinycc's lib/ssp.c (the canary) and
 * lib/ubsan.c (clang's UBSan handlers), in libtcc1.a.  The frames that read
 * the canary and the calls to the handlers are its codegen, and libtcc1.a is
 * linked even under -nostdlib (only -nodefaultlibs leaves it out), so a
 * program that asks for either gets it whatever library it links.  This libc
 * only calls into the stack protector: crt1 seeds the canary.
 *
 * No public header declares these (gcc keeps such declarations in libgcc's
 * internal libgcc2.h, LLVM in compiler-rt's), so neither do this libc's: the
 * declarations here are for the sources that call them, which is what
 * -Wmissing-prototypes asks for.  Private: in internal/, which `make
 * install` does not copy, and included by a relative path.  The signatures
 * are the ABI the compilers call.
 *
 * yasc: in a yasc unit (__YASC__) the header says `#pragma yasc` and its
 * pointers are `view` -- borrowed for the call, never freed or kept, not null:
 * the stack-protector seed is only mixed in as a number.  RT_VIEW carries
 * that to regular C, where it is nothing, so one declaration serves both.  It
 * is defined after the pragma: the yasc words of a regular C header stay
 * identifiers, also in its macros (sys/_attrs.h). */

#ifndef _LIBC_INTERNAL_COMPILER_RT_H
#define _LIBC_INTERNAL_COMPILER_RT_H

#include <stdint.h>

#ifdef __YASC__
#pragma yasc
#define RT_VIEW view
#else
#define RT_VIEW
#endif

/* libs/tinycc/lib/ssp.c, in libtcc1.a: -fstack-protector's canary, read in
 * every protected prologue and epilogue; crt1 seeds it (__stack_chk_init)
 * before the constructors, and a changed canary ends the program
 * (__stack_chk_fail).  Declared here for the callers in this libc. */
extern uintptr_t __stack_chk_guard;
void __stack_chk_init(void *RT_VIEW seed);
__attribute__((noreturn)) void __stack_chk_fail(void);

#endif /* _LIBC_INTERNAL_COMPILER_RT_H */
