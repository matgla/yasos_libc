// Copyright (c) 2025 Mateusz Stadnik <matgla@live.com>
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

/* C header of yasc module complex (complex.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_COMPLEX_H
#define YASC_MODULE_COMPLEX_H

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

#ifndef YASC_MODULE_COMPLEX_BLOCKS

#define _Complex_I (0.0f + 1.0fi)
#define I _Complex_I
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr _Complex_I
#pragma tcc yasc_constexpr I
#endif
#endif

#ifdef __YASC__
#pragma yasc import complex
#else
#define complex _Complex
#define CMPLX(x, y) __builtin_complex((double)(x), (double)(y))
#define CMPLXF(x, y) __builtin_complex((float)(x), (float)(y))
#define CMPLXL(x, y) __builtin_complex((long double)(x), (long double)(y))
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex cacos(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex cacosf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex cacosl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex casin(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex casinf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex casinl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex catan(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex catanf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex catanl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex ccos(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex ccosf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex ccosl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex csin(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex csinf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex csinl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex ctan(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex ctanf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex ctanl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex cacosh(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex cacoshf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex cacoshl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex casinh(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex casinhf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex casinhl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex catanh(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex catanhf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex catanhl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex ccosh(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex ccoshf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex ccoshl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex csinh(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex csinhf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex csinhl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex ctanh(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex ctanhf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex ctanhl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex cexp(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex cexpf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex cexpl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex clog(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex clogf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex clogl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double cabs(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float cabsf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double cabsl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex cpow(double _Complex x, double _Complex y);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex cpowf(float _Complex x, float _Complex y);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex cpowl(long double _Complex x, long double _Complex y);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex csqrt(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex csqrtf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex csqrtl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double carg(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float cargf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double cargl(long double _Complex z);
double cimag(double _Complex z);
float cimagf(float _Complex z);
long double cimagl(long double _Complex z);
double _Complex conj(double _Complex z);
float _Complex conjf(float _Complex z);
long double _Complex conjl(long double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") double _Complex cproj(double _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") float _Complex cprojf(float _Complex z);
__yasc_unimplemented("only creal, cimag and conj are written") long double _Complex cprojl(long double _Complex z);
double creal(double _Complex z);
float crealf(float _Complex z);
long double creall(long double _Complex z);
#endif

#endif
