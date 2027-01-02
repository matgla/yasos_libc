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

/* C header of yasc module stdio.print (print.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDIO_PRINT_H
#define YASC_MODULE_STDIO_PRINT_H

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

#ifndef YASC_MODULE_STDIO_PRINT_BLOCKS




#define _PRINTF_NAN_LEN_MAX 4
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr _PRINTF_NAN_LEN_MAX
#endif
#endif

#ifdef __YASC__
#pragma yasc import stdio.print
#else
typedef __builtin_va_list va_list;
typedef __SIZE_TYPE__ size_t;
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
int fputc(int c, FILE * fp) __attribute__((__nonnull__(2)));
int putchar(int c);
int fputs(const char * s, FILE * fp) __attribute__((__nonnull__(1, 2)));
int puts(const char * s) __attribute__((__nonnull__(1)));
size_t fwrite(const void * s, size_t sz, size_t n, FILE * fp) __attribute__((__nonnull__(4)));
void perror(const char * s);
int printf(const char * fmt, ...) __attribute__((__nonnull__(1)));
int vprintf(const char * fmt, va_list ap) __attribute__((__nonnull__(1)));
int fprintf(FILE * fp, const char * fmt, ...) __attribute__((__nonnull__(1, 2)));
int vfprintf(FILE * fp, const char * fmt, va_list ap) __attribute__((__nonnull__(1, 2)));
#define putc(c, fp) fputc(c, fp)
int sprintf(char * restrict dst, char const * fmt, ...) __yasc_attr(__yasc_unsafe__("nothing bounds the output")) __attribute__((__nonnull__(1, 2)));
int vsprintf(char * restrict dst, char const * fmt, va_list ap) __yasc_attr(__yasc_unsafe__("nothing bounds the output")) __attribute__((__nonnull__(1, 2)));
int snprintf(char dst[], size_t sz, char const * fmt, ...) __attribute__((__nonnull__(3)));
int vsnprintf(char dst[], size_t sz, char const * fmt, va_list ap) __attribute__((__nonnull__(3)));
int dprintf(int fildes, char const * format, ...) __yasc_attr(__yasc_discard__) __attribute__((__nonnull__(2)));
int vdprintf(int fildes, char const * format, va_list ap) __attribute__((__nonnull__(2)));
__yasc_unimplemented("use snprintf() into your own buffer") int asprintf(char * * strp, char const * fmt, ...) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("use vsnprintf() into your own buffer") int vasprintf(char * * strp, char const * fmt, va_list ap) __attribute__((__nonnull__(1, 2)));
#endif

#endif
