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

/* C header of yasc module wchar.conv (conv.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_WCHAR_CONV_H
#define YASC_MODULE_WCHAR_CONV_H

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

#ifndef YASC_MODULE_WCHAR_CONV_BLOCKS


#endif

#ifdef __YASC__
#pragma yasc import wchar.conv
#else
typedef __SIZE_TYPE__ size_t;
typedef __WCHAR_TYPE__ wchar_t;
typedef __WINT_TYPE__ wint_t;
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
#endif

#endif
