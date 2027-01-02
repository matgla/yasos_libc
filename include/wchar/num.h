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

/* C header of yasc module wchar.num (num.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_WCHAR_NUM_H
#define YASC_MODULE_WCHAR_NUM_H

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

#ifndef YASC_MODULE_WCHAR_NUM_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import wchar.num
#else
typedef __WCHAR_TYPE__ wchar_t;
__yasc_unimplemented("wide-string conversions are not written yet") long wcstol(wchar_t const * nptr, wchar_t * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") long __yasc_cg_wcstol(wchar_t const * nptr, const wchar_t * * endptr, int base) __asm__("wcstol");
#define wcstol(nptr, endptr, base) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstol, default: wcstol)(nptr, endptr, base)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") long long wcstoll(wchar_t const * nptr, wchar_t * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") long long __yasc_cg_wcstoll(wchar_t const * nptr, const wchar_t * * endptr, int base) __asm__("wcstoll");
#define wcstoll(nptr, endptr, base) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstoll, default: wcstoll)(nptr, endptr, base)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") unsigned long wcstoul(wchar_t const * nptr, wchar_t * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") unsigned long __yasc_cg_wcstoul(wchar_t const * nptr, const wchar_t * * endptr, int base) __asm__("wcstoul");
#define wcstoul(nptr, endptr, base) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstoul, default: wcstoul)(nptr, endptr, base)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") unsigned long long wcstoull(wchar_t const * nptr, wchar_t * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") unsigned long long __yasc_cg_wcstoull(wchar_t const * nptr, const wchar_t * * endptr, int base) __asm__("wcstoull");
#define wcstoull(nptr, endptr, base) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstoull, default: wcstoull)(nptr, endptr, base)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") double wcstod(wchar_t const * nptr, wchar_t * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") double __yasc_cg_wcstod(wchar_t const * nptr, const wchar_t * * endptr) __asm__("wcstod");
#define wcstod(nptr, endptr) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstod, default: wcstod)(nptr, endptr)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") float wcstof(wchar_t const * nptr, wchar_t * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") float __yasc_cg_wcstof(wchar_t const * nptr, const wchar_t * * endptr) __asm__("wcstof");
#define wcstof(nptr, endptr) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstof, default: wcstof)(nptr, endptr)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") long double wcstold(wchar_t const * nptr, wchar_t * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") long double __yasc_cg_wcstold(wchar_t const * nptr, const wchar_t * * endptr) __asm__("wcstold");
#define wcstold(nptr, endptr) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstold, default: wcstold)(nptr, endptr)
#endif
#endif

#endif
