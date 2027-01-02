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

/* stdio.file: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module wchar.io (io.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_WCHAR_IO_H
#define YASC_MODULE_WCHAR_IO_H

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

#ifndef YASC_MODULE_WCHAR_IO_BLOCKS



#endif

#ifdef __YASC__
#pragma yasc import wchar.io
#else
typedef __builtin_va_list va_list;
typedef __SIZE_TYPE__ size_t;
typedef __WCHAR_TYPE__ wchar_t;
typedef __WINT_TYPE__ wint_t;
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
