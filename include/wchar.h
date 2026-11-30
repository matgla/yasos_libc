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

/* C header of yasc module wchar (wchar.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_WCHAR_H
#define YASC_MODULE_WCHAR_H
#include <stddef.h>

#define WEOF 0xffffffffU
#define WINT_WIDTH 32
#define WINT_MAX 0xffffffffU
#define WINT_MIN 0U
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr WEOF
#pragma tcc yasc_constexpr WINT_WIDTH
#pragma tcc yasc_constexpr WINT_MAX
#pragma tcc yasc_constexpr WINT_MIN
#endif

#ifdef __YASC__
#pragma yasc import wchar
#else
typedef struct mbstate_t {
  int __count;
  unsigned char __value[4];
} mbstate_t;
size_t wcrtomb(char * s, wchar_t wc, mbstate_t * ps);
int wcwidth(wchar_t wc);
wchar_t * wmemcpy(wchar_t dst[], wchar_t const src[], size_t n) __attribute__((__nonnull__(1, 2)));
wchar_t * wmemmove(wchar_t dst[], wchar_t const src[], size_t n) __attribute__((__nonnull__(1, 2)));
wchar_t * wmemset(wchar_t dst[], wchar_t c, size_t n) __attribute__((__nonnull__(1)));
int wmemcmp(wchar_t const a[], wchar_t const b[], size_t n) __attribute__((__nonnull__(1, 2)));
#endif

#endif
