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

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* stdio.file: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdio.access (access.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDIO_ACCESS_H
#define YASC_MODULE_STDIO_ACCESS_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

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

#ifndef YASC_MODULE_STDIO_ACCESS_BLOCKS


#endif

#ifdef __YASC__
#pragma yasc import stdio.access
#else
typedef __SIZE_TYPE__ size_t;
typedef signed long off_t;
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
typedef long fpos_t;
int fclose(FILE * fp);
FILE * fopen(const char * path, const char * mode) __yasc_attr(__malloc__(fclose, 1)) __attribute__((__nonnull__(1, 2)));
FILE * freopen(const char * path, const char * mode, FILE * fp) __attribute__((__nonnull__(2, 3)));
FILE * fmemopen(void * buf, size_t size, const char * mode) __yasc_attr(__malloc__(fclose, 1)) __attribute__((__nonnull__(3)));
int pclose(FILE * stream);
int fflush(FILE * fp);
int setvbuf(FILE * fp, char * buf, int mode, size_t size) __attribute__((__nonnull__(1)));
void setbuf(FILE * fp, char * buf) __attribute__((__nonnull__(1)));
int fseek(FILE * fp, long offset, int whence) __attribute__((__nonnull__(1)));
long ftell(FILE * fp) __attribute__((__nonnull__(1)));
void rewind(FILE * fp) __attribute__((__nonnull__(1)));
int fgetpos(FILE * fp, fpos_t * pos) __attribute__((__nonnull__(1, 2)));
int fsetpos(FILE * fp, const fpos_t * pos) __attribute__((__nonnull__(1, 2)));
int ferror(FILE * stream) __attribute__((__nonnull__(1)));
void clearerr(FILE * fp) __attribute__((__nonnull__(1)));
int fileno(FILE * fp) __attribute__((__nonnull__(1)));
FILE * fdopen(int fd, char const * mode) __attribute__((__nonnull__(2)));
__yasc_unimplemented("no pipes to a command yet") FILE * popen(char const * command, char const * mode) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("temporary files are not written yet") FILE * tmpfile(void);
__yasc_unimplemented("growing memory streams are not written yet") FILE * open_memstream(char * * bufp, size_t * sizep) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("use fseek()") int fseeko(FILE * fp, off_t offset, int whence) __attribute__((__nonnull__(1)));
__yasc_unimplemented("use ftell()") off_t ftello(FILE * fp) __attribute__((__nonnull__(1)));
#endif

#endif
