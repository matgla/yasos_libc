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

/* stdint: */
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

/* locale: */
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

/* stdio.file: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

/* time.zone: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module wchar (wchar.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_WCHAR_H
#define YASC_MODULE_WCHAR_H
#include <limits.h>
#include <stddef.h>
#include <sys/types.h>
#include <locale.h>
#include <time/zone.h>
#include <stdarg.h>
#include <stdio/file.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_attr
#ifdef __TINYC__
#define __yasc_attr(...) __attribute__((__VA_ARGS__))
#else
#define __yasc_attr(...)
#endif
#endif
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


#define INT32_MIN (-2147483647 - 1)
#define INT32_MAX 2147483647
#if defined ( __WCHAR_MAX__ )
#define WCHAR_MAX __WCHAR_MAX__
#define WCHAR_MIN __WCHAR_MIN__
#else
#define WCHAR_MAX INT32_MAX
#define WCHAR_MIN INT32_MIN
#endif



#define WEOF 0xffffffffU
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr INT32_MIN
#pragma tcc yasc_constexpr INT32_MAX
#pragma tcc yasc_constexpr WCHAR_MAX
#pragma tcc yasc_constexpr WCHAR_MIN
#pragma tcc yasc_constexpr WEOF
#endif

#ifdef __YASC__
#pragma yasc import wchar
#else
typedef __builtin_va_list va_list;
typedef unsigned char locale_t;
#ifndef __yasc_def_stdio_file_FILE
#define __yasc_def_stdio_file_FILE
typedef struct {
  int fd;
  int back;
  char * ibuf, * obuf;
  int isize, osize;
  int ilen, olen;
  int iown, oown;
  int icur;
  int ostat;
  int istat;
  int full;
} FILE;
#endif
#ifndef __yasc_def_time_zone_tm
#define __yasc_def_time_zone_tm
struct tm {
  int tm_sec;
  int tm_min;
  int tm_hour;
  int tm_mday;
  int tm_mon;
  int tm_year;
  int tm_wday;
  int tm_yday;
  int tm_isdst;
  long tm_gmtoff;
  const char * tm_zone;
};
#endif
#ifndef __yasc_def_wchar_types_mbstate_t
#define __yasc_def_wchar_types_mbstate_t
typedef struct {
  int __count;
  unsigned char __value[4];
} mbstate_t;
#endif
__yasc_unimplemented("only wcrtomb of the multibyte conversions is written") wint_t btowc(int c);
__yasc_unimplemented("only wcrtomb of the multibyte conversions is written") int wctob(wint_t c);
__yasc_unimplemented("only wcrtomb of the multibyte conversions is written") int mbsinit(mbstate_t const * ps);
__yasc_unimplemented("only wcrtomb of the multibyte conversions is written") size_t mbrlen(char const * s, size_t n, mbstate_t * ps);
__yasc_unimplemented("only wcrtomb of the multibyte conversions is written") size_t mbrtowc(wchar_t * pwc, char const * s, size_t n, mbstate_t * ps);
size_t wcrtomb(char * s, wchar_t wc, mbstate_t * ps);
__yasc_unimplemented("only wcrtomb of the multibyte conversions is written") size_t mbsrtowcs(wchar_t dst[], const char * * src, size_t len, mbstate_t * ps) __attribute__((__nonnull__(2)));
__yasc_unimplemented("only wcrtomb of the multibyte conversions is written") size_t mbsnrtowcs(wchar_t dst[], const char * * src, size_t nmc, size_t len, mbstate_t * ps) __attribute__((__nonnull__(2)));
__yasc_unimplemented("only wcrtomb of the multibyte conversions is written") size_t wcsrtombs(char dst[], const wchar_t * * src, size_t len, mbstate_t * ps) __attribute__((__nonnull__(2)));
__yasc_unimplemented("only wcrtomb of the multibyte conversions is written") size_t wcsnrtombs(char dst[], const wchar_t * * src, size_t nwc, size_t len, mbstate_t * ps) __attribute__((__nonnull__(2)));
wchar_t * wmemcpy(wchar_t dst[], wchar_t const src[], size_t n) __attribute__((__nonnull__(1, 2)));
wchar_t * wmemmove(wchar_t dst[], wchar_t const src[], size_t n) __attribute__((__nonnull__(1, 2)));
wchar_t * wmemset(wchar_t dst[], wchar_t c, size_t n) __attribute__((__nonnull__(1)));
int wmemcmp(wchar_t const a[], wchar_t const b[], size_t n) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wmemchr is not written yet") wchar_t * wmemchr(wchar_t const * s, wchar_t c, size_t n);
__yasc_unimplemented("wide strings are not written yet") size_t wcslen(wchar_t const * s) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide strings are not written yet") size_t wcsnlen(wchar_t const * s, size_t n) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcscpy(wchar_t * dst, wchar_t const * src) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcpcpy(wchar_t * dst, wchar_t const * src) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcsncpy(wchar_t dst[], wchar_t const * src, size_t n) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcpncpy(wchar_t dst[], wchar_t const * src, size_t n) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcscat(wchar_t * dst, wchar_t const * src) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcsncat(wchar_t * dst, wchar_t const * src, size_t n) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") size_t wcslcpy(wchar_t dst[], wchar_t const * src, size_t n) __attribute__((__nonnull__(2)));
__yasc_unimplemented("wide strings are not written yet") size_t wcslcat(wchar_t dst[], wchar_t const * src, size_t n) __attribute__((__nonnull__(2)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcsdup(wchar_t const * s) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide strings are not written yet") int wcscmp(wchar_t const * a, wchar_t const * b) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") int wcsncmp(wchar_t const * a, wchar_t const * b, size_t n) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") int wcscasecmp(wchar_t const * a, wchar_t const * b) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") int wcscasecmp_l(wchar_t const * a, wchar_t const * b, locale_t locale) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") int wcsncasecmp(wchar_t const * a, wchar_t const * b, size_t n) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") int wcsncasecmp_l(wchar_t const * a, wchar_t const * b, size_t n, locale_t locale) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") int wcscoll(wchar_t const * a, wchar_t const * b) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") int wcscoll_l(wchar_t const * a, wchar_t const * b, locale_t locale) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") size_t wcsxfrm(wchar_t dst[], wchar_t const * src, size_t n) __attribute__((__nonnull__(2)));
__yasc_unimplemented("wide strings are not written yet") size_t wcsxfrm_l(wchar_t dst[], wchar_t const * src, size_t n, locale_t locale) __attribute__((__nonnull__(2)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcschr(wchar_t const * s, wchar_t c) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcsrchr(wchar_t const * s, wchar_t c) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcspbrk(wchar_t const * s, wchar_t const * accept) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcsstr(wchar_t const * s, wchar_t const * r) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") size_t wcsspn(wchar_t const * s, wchar_t const * accept) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") size_t wcscspn(wchar_t const * s, wchar_t const * reject) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide strings are not written yet") wchar_t * wcstok(wchar_t * str, wchar_t const * delimiters, wchar_t * * saveptr) __attribute__((__nonnull__(2, 3)));
int wcwidth(wchar_t wc);
__yasc_unimplemented("wide strings are not written yet") int wcswidth(wchar_t const s[], size_t n);
__yasc_unimplemented("use strftime and convert the result") size_t wcsftime(wchar_t s[], size_t n, wchar_t const * format, struct tm const * timeptr) __attribute__((__nonnull__(1, 3, 4)));
__yasc_unimplemented("wide-string conversions are not written yet") long wcstol(wchar_t const * nptr, wchar_t * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") long __yasc_cg_wcstol(wchar_t const * nptr, const wchar_t * * endptr, int base) __asm__("wcstol");
#define wcstol(nptr, endptr, base) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstol, default: wcstol)(nptr, endptr, base)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") long long wcstoll(wchar_t const * nptr, wchar_t * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") long long __yasc_cg_wcstoll(wchar_t const * nptr, const wchar_t * * endptr, int base) __asm__("wcstoll");
#define wcstoll(nptr, endptr, base) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstoll, default: wcstoll)(nptr, endptr, base)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") unsigned long wcstoul(wchar_t const * nptr, wchar_t * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") unsigned long __yasc_cg_wcstoul(wchar_t const * nptr, const wchar_t * * endptr, int base) __asm__("wcstoul");
#define wcstoul(nptr, endptr, base) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstoul, default: wcstoul)(nptr, endptr, base)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") unsigned long long wcstoull(wchar_t const * nptr, wchar_t * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") unsigned long long __yasc_cg_wcstoull(wchar_t const * nptr, const wchar_t * * endptr, int base) __asm__("wcstoull");
#define wcstoull(nptr, endptr, base) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstoull, default: wcstoull)(nptr, endptr, base)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") double wcstod(wchar_t const * nptr, wchar_t * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") double __yasc_cg_wcstod(wchar_t const * nptr, const wchar_t * * endptr) __asm__("wcstod");
#define wcstod(nptr, endptr) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstod, default: wcstod)(nptr, endptr)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") float wcstof(wchar_t const * nptr, wchar_t * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") float __yasc_cg_wcstof(wchar_t const * nptr, const wchar_t * * endptr) __asm__("wcstof");
#define wcstof(nptr, endptr) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstof, default: wcstof)(nptr, endptr)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") long double wcstold(wchar_t const * nptr, wchar_t * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") long double __yasc_cg_wcstold(wchar_t const * nptr, const wchar_t * * endptr) __asm__("wcstold");
#define wcstold(nptr, endptr) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstold, default: wcstold)(nptr, endptr)
#endif
__yasc_unimplemented("wide-character I/O is not written yet") wint_t fgetwc(FILE * stream) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide-character I/O is not written yet") wint_t getwc(FILE * stream) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide-character I/O is not written yet") wint_t getwchar(void);
__yasc_unimplemented("wide-character I/O is not written yet") wchar_t * fgetws(wchar_t ws[], int n, FILE * stream) __attribute__((__nonnull__(1, 3)));
__yasc_unimplemented("wide-character I/O is not written yet") wint_t ungetwc(wint_t wc, FILE * stream) __attribute__((__nonnull__(2)));
__yasc_unimplemented("wide-character I/O is not written yet") wint_t fputwc(wchar_t wc, FILE * stream) __yasc_attr(__yasc_discard__) __attribute__((__nonnull__(2)));
__yasc_unimplemented("wide-character I/O is not written yet") wint_t putwc(wchar_t wc, FILE * stream) __yasc_attr(__yasc_discard__) __attribute__((__nonnull__(2)));
__yasc_unimplemented("wide-character I/O is not written yet") wint_t putwchar(wchar_t wc) __yasc_attr(__yasc_discard__);
__yasc_unimplemented("wide-character I/O is not written yet") int fputws(wchar_t const * ws, FILE * stream) __yasc_attr(__yasc_discard__) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide-character I/O is not written yet") int fwide(FILE * stream, int mode) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide-character I/O is not written yet") FILE * open_wmemstream(wchar_t * * bufp, size_t * sizep) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide-character I/O is not written yet") int wprintf(wchar_t const * format, ...) __yasc_attr(__yasc_discard__) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide-character I/O is not written yet") int fwprintf(FILE * stream, wchar_t const * format, ...) __yasc_attr(__yasc_discard__) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide-character I/O is not written yet") int swprintf(wchar_t ws[], size_t n, wchar_t const * format, ...) __attribute__((__nonnull__(3)));
__yasc_unimplemented("wide-character I/O is not written yet") int vwprintf(wchar_t const * format, va_list ap) __yasc_attr(__yasc_discard__) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide-character I/O is not written yet") int vfwprintf(FILE * stream, wchar_t const * format, va_list ap) __yasc_attr(__yasc_discard__) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide-character I/O is not written yet") int vswprintf(wchar_t ws[], size_t n, wchar_t const * format, va_list ap) __attribute__((__nonnull__(3)));
__yasc_unimplemented("wide-character I/O is not written yet") int wscanf(wchar_t const * format, ...) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide-character I/O is not written yet") int fwscanf(FILE * stream, wchar_t const * format, ...) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide-character I/O is not written yet") int swscanf(wchar_t const * s, wchar_t const * format, ...) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide-character I/O is not written yet") int vwscanf(wchar_t const * format, va_list ap) __attribute__((__nonnull__(1)));
__yasc_unimplemented("wide-character I/O is not written yet") int vfwscanf(FILE * stream, wchar_t const * format, va_list ap) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wide-character I/O is not written yet") int vswscanf(wchar_t const * s, wchar_t const * format, va_list ap) __attribute__((__nonnull__(1, 2)));
#endif

#endif
