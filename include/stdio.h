// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// *printf formatting: Copyright (C) 2020 Marcel Rodrigues (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* sys._stdio: */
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

/* C header of yasc module stdio (stdio.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDIO_H
#define YASC_MODULE_STDIO_H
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

#ifndef YASC_MODULE_STDIO_BLOCKS


#define EOF (-1)
#define BUFSIZ 256

#define __STDC_VERSION_STDIO_H__ 202311L
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define _IONBF 1
#define _IOLBF 2
#define _IOFBF 0
#define FILENAME_MAX 128
#define FOPEN_MAX 16


#define _PRINTF_NAN_LEN_MAX 4

#define P_tmpdir "/tmp"
#define L_tmpnam 32
#define TMP_MAX 16384
#define L_ctermid 32
#define RENAME_NOREPLACE (1 << 0)
#define RENAME_EXCHANGE (1 << 1)
#define RENAME_WHITEOUT (1 << 2)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr EOF
#pragma tcc yasc_constexpr BUFSIZ
#pragma tcc yasc_constexpr __STDC_VERSION_STDIO_H__
#pragma tcc yasc_constexpr SEEK_SET
#pragma tcc yasc_constexpr SEEK_CUR
#pragma tcc yasc_constexpr SEEK_END
#pragma tcc yasc_constexpr _IONBF
#pragma tcc yasc_constexpr _IOLBF
#pragma tcc yasc_constexpr _IOFBF
#pragma tcc yasc_constexpr FILENAME_MAX
#pragma tcc yasc_constexpr FOPEN_MAX
#pragma tcc yasc_constexpr _PRINTF_NAN_LEN_MAX
#pragma tcc yasc_constexpr P_tmpdir
#pragma tcc yasc_constexpr L_tmpnam
#pragma tcc yasc_constexpr TMP_MAX
#pragma tcc yasc_constexpr L_ctermid
#pragma tcc yasc_constexpr RENAME_NOREPLACE
#pragma tcc yasc_constexpr RENAME_EXCHANGE
#pragma tcc yasc_constexpr RENAME_WHITEOUT
#endif
#endif

#ifdef __YASC__
#pragma yasc import stdio
#else
typedef __builtin_va_list va_list;
typedef intptr_t ssize_t;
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
extern FILE * stdin;
extern FILE * stdout;
extern FILE * stderr;
typedef __SIZE_TYPE__ size_t;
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
int fgetc(FILE * fp) __attribute__((__nonnull__(1)));
#define getc(fp) fgetc(fp)
int getchar(void);
int ungetc(int c, FILE * fp) __attribute__((__nonnull__(2)));
int vfscanf(FILE * fp, char const * fmt, va_list ap) __attribute__((__nonnull__(1, 2)));
int fscanf(FILE * fp, char const * fmt, ...) __attribute__((__nonnull__(1, 2)));
int scanf(char const * fmt, ...) __attribute__((__nonnull__(1)));
int vscanf(char const * fmt, va_list ap) __attribute__((__nonnull__(1)));
int vsscanf(char const * s, char const * fmt, va_list ap) __attribute__((__nonnull__(1, 2)));
int sscanf(char const * s, char const * fmt, ...) __attribute__((__nonnull__(1, 2)));
char * fgets(char s[], int sz, FILE * fp) __attribute__((__nonnull__(1, 3)));
size_t fread(void * restrict v, size_t sz, size_t n, FILE * fp) __attribute__((__nonnull__(1, 4)));
int feof(FILE * fp) __attribute__((__nonnull__(1)));
ssize_t getdelim(char * * lineptr, size_t * n, int delimiter, FILE * stream) __attribute__((__nonnull__(4)));
ssize_t getline(char * * lineptr, size_t * n, FILE * fp) __attribute__((__nonnull__(3)));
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
__yasc_unimplemented("streams have no locks") void flockfile(FILE * fp) __attribute__((__nonnull__(1)));
__yasc_unimplemented("streams have no locks") int ftrylockfile(FILE * fp) __attribute__((__nonnull__(1)));
__yasc_unimplemented("streams have no locks") void funlockfile(FILE * fp) __attribute__((__nonnull__(1)));
__yasc_unimplemented("use getc()") int getc_unlocked(FILE * fp) __attribute__((__nonnull__(1)));
__yasc_unimplemented("use getchar()") int getchar_unlocked(void);
__yasc_unimplemented("use putc()") int putc_unlocked(int c, FILE * fp) __attribute__((__nonnull__(2)));
__yasc_unimplemented("use putchar()") int putchar_unlocked(int c);
int remove(char const * pathname) __attribute__((__nonnull__(1)));
int rename(const char * oldpath, const char * newpath) __attribute__((__nonnull__(1, 2)));
int renameat(int olddirfd, char const * oldpath, int newdirfd, char const * newpath) __attribute__((__nonnull__(2, 4)));
int renameat2(int olddirfd, char const * oldpath, int newdirfd, char const * newpath, unsigned int flags) __attribute__((__nonnull__(2, 4)));
char * tmpnam(char * buffer);
__yasc_unimplemented("the controlling terminal has no name") char * ctermid(char * buffer);
#endif

#endif
