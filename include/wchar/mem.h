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

/* C header of yasc module wchar.mem (mem.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_WCHAR_MEM_H
#define YASC_MODULE_WCHAR_MEM_H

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

#ifndef YASC_MODULE_WCHAR_MEM_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import wchar.mem
#else
typedef __SIZE_TYPE__ size_t;
typedef __WCHAR_TYPE__ wchar_t;
wchar_t * wmemcpy(wchar_t dst[], wchar_t const src[], size_t n) __attribute__((__nonnull__(1, 2)));
wchar_t * wmemmove(wchar_t dst[], wchar_t const src[], size_t n) __attribute__((__nonnull__(1, 2)));
wchar_t * wmemset(wchar_t dst[], wchar_t c, size_t n) __attribute__((__nonnull__(1)));
int wmemcmp(wchar_t const a[], wchar_t const b[], size_t n) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wmemchr is not written yet") wchar_t * wmemchr(wchar_t const * s, wchar_t c, size_t n);
#endif

#endif
