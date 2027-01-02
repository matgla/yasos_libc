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

/* time.zone: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module wchar.str (str.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_WCHAR_STR_H
#define YASC_MODULE_WCHAR_STR_H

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

#ifndef YASC_MODULE_WCHAR_STR_BLOCKS


#endif

#ifdef __YASC__
#pragma yasc import wchar.str
#else
typedef __SIZE_TYPE__ size_t;
typedef __WCHAR_TYPE__ wchar_t;
typedef unsigned char locale_t;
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
#endif

#endif
