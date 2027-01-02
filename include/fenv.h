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

/* C header of yasc module fenv (fenv.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_FENV_H
#define YASC_MODULE_FENV_H

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_unimplemented
#if defined(__TINYC__) && defined(__has_attribute)
#if __has_attribute(__yasc_unimplemented__)
#define __yasc_unimplemented(why) __attribute__((__yasc_unimplemented__(why)))
#endif
#endif
#ifndef __yasc_unimplemented
#if defined(__GNUC__) || defined(__clang__) || defined(__TINYC__)
#define __yasc_unimplemented(why) __attribute__((__deprecated__("unimplemented: " why)))
#else
#define __yasc_unimplemented(why)
#endif
#endif
#endif

#ifndef YASC_MODULE_FENV_BLOCKS

#define FE_INVALID 0x01
#define FE_DIVBYZERO 0x02
#define FE_OVERFLOW 0x04
#define FE_UNDERFLOW 0x08
#define FE_INEXACT 0x10
#define FE_ALL_EXCEPT 0x1f
#define FE_TONEAREST 0x000000
#define FE_UPWARD 0x400000
#define FE_DOWNWARD 0x800000
#define FE_TOWARDZERO 0xc00000
#define FE_DFL_ENV (&__fe_dfl_env)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr FE_INVALID
#pragma tcc yasc_constexpr FE_DIVBYZERO
#pragma tcc yasc_constexpr FE_OVERFLOW
#pragma tcc yasc_constexpr FE_UNDERFLOW
#pragma tcc yasc_constexpr FE_INEXACT
#pragma tcc yasc_constexpr FE_ALL_EXCEPT
#pragma tcc yasc_constexpr FE_TONEAREST
#pragma tcc yasc_constexpr FE_UPWARD
#pragma tcc yasc_constexpr FE_DOWNWARD
#pragma tcc yasc_constexpr FE_TOWARDZERO
#pragma tcc yasc_constexpr FE_DFL_ENV
#endif
#endif

#ifdef __YASC__
#pragma yasc import fenv
#else
#ifndef __yasc_def_fenv_fenv
#define __yasc_def_fenv_fenv
typedef struct fenv {
  unsigned int __fpscr;
} fenv_t;
#endif
typedef unsigned int fexcept_t;
extern const fenv_t __fe_dfl_env;
__yasc_unimplemented("the floating-point environment is not reached yet") int feclearexcept(int excepts);
__yasc_unimplemented("the floating-point environment is not reached yet") int fegetexceptflag(fexcept_t * flagp, int excepts) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the floating-point environment is not reached yet") int feraiseexcept(int excepts);
__yasc_unimplemented("the floating-point environment is not reached yet") int fesetexceptflag(fexcept_t const * flagp, int excepts) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the floating-point environment is not reached yet") int fetestexcept(int excepts);
__yasc_unimplemented("the floating-point environment is not reached yet") int fegetround(void);
__yasc_unimplemented("the floating-point environment is not reached yet") int fesetround(int round);
__yasc_unimplemented("the floating-point environment is not reached yet") int fegetenv(fenv_t * envp) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the floating-point environment is not reached yet") int feholdexcept(fenv_t * envp) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the floating-point environment is not reached yet") int fesetenv(fenv_t const * envp) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the floating-point environment is not reached yet") int feupdateenv(fenv_t const * envp) __attribute__((__nonnull__(1)));
#endif

#endif
