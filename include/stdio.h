// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// *printf formatting: Copyright (C) 2020 Marcel Rodrigues (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* stdio.file: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdio (stdio.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDIO_H
#define YASC_MODULE_STDIO_H
#include <sys/_stdio.h>
#include <stddef.h>
#include <sys/types.h>
#include <stdarg.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_attr
#ifdef __TINYC__
#define __yasc_attr(...) __attribute__((__VA_ARGS__))
#else
#define __yasc_attr(...)
#endif
#endif

#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define _IONBF 1
#define _IOLBF 2
#define _IOFBF 0
#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2
#define STDIO_OBUF_LAZY (-1)

#define P_tmpdir "/tmp"
#define L_tmpnam 32
#define TMP_MAX 16384
#define RENAME_NOREPLACE (1 << 0)
#define RENAME_EXCHANGE (1 << 1)
#define RENAME_WHITEOUT (1 << 2)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr SEEK_SET
#pragma tcc yasc_constexpr SEEK_CUR
#pragma tcc yasc_constexpr SEEK_END
#pragma tcc yasc_constexpr _IONBF
#pragma tcc yasc_constexpr _IOLBF
#pragma tcc yasc_constexpr _IOFBF
#pragma tcc yasc_constexpr STDIN_FILENO
#pragma tcc yasc_constexpr STDOUT_FILENO
#pragma tcc yasc_constexpr STDERR_FILENO
#pragma tcc yasc_constexpr STDIO_OBUF_LAZY
#pragma tcc yasc_constexpr P_tmpdir
#pragma tcc yasc_constexpr L_tmpnam
#pragma tcc yasc_constexpr TMP_MAX
#pragma tcc yasc_constexpr RENAME_NOREPLACE
#pragma tcc yasc_constexpr RENAME_EXCHANGE
#pragma tcc yasc_constexpr RENAME_WHITEOUT
#endif

#ifdef __YASC__
#pragma yasc import stdio
#else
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
} FILE;
typedef long fpos_t;
extern FILE * stdin;
extern FILE * stdout;
extern FILE * stderr;
void setbuf(FILE const * fp, char const * buf) __attribute__((__nonnull__(1)));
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
long fread(void * v, long sz, long n, FILE * fp) __attribute__((__nonnull__(1, 4)));
int feof(FILE const * fp) __attribute__((__nonnull__(1)));
ssize_t getdelim(char * * lineptr, size_t * n, int delimiter, FILE * stream) __attribute__((__nonnull__(4)));
ssize_t getline(char * * lineptr, size_t * n, FILE * fp) __attribute__((__nonnull__(3)));
int fclose(FILE * fp);
FILE * fopen(const char * path, const char * mode) __yasc_attr(__malloc__(fclose, 1)) __attribute__((__nonnull__(1, 2)));
FILE * freopen(const char * path, const char * mode, FILE * fp) __attribute__((__nonnull__(2, 3)));
int fflush(FILE * fp);
FILE * tmpfile(void) __yasc_attr(__malloc__(fclose, 1));
int fputc(int c, FILE * fp) __attribute__((__nonnull__(2)));
int putchar(int c);
int printf(const char * fmt, ...) __attribute__((__nonnull__(1)));
int vprintf(const char * fmt, va_list ap) __attribute__((__nonnull__(1)));
int fprintf(FILE * fp, const char * fmt, ...) __attribute__((__nonnull__(1, 2)));
int sprintf(char * dst, const char * fmt, ...) __attribute__((__nonnull__(1, 2))) __yasc_attr(__yasc_unsafe__("nothing bounds the output"));
int vsprintf(char * dst, const char * fmt, va_list ap) __attribute__((__nonnull__(1, 2))) __yasc_attr(__yasc_unsafe__("nothing bounds the output"));
int vfprintf(FILE * fp, const char * fmt, va_list ap) __attribute__((__nonnull__(1, 2)));
int fputs(const char * s, FILE * fp) __attribute__((__nonnull__(1, 2)));
int ferror(FILE * stream) __attribute__((__nonnull__(1)));
int puts(const char * s) __attribute__((__nonnull__(1)));
int pclose(FILE * stream);
int fseek(FILE * fp, long offset, int whence) __attribute__((__nonnull__(1)));
long ftell(FILE * fp) __attribute__((__nonnull__(1)));
void rewind(FILE * fp) __attribute__((__nonnull__(1)));
int fgetpos(FILE * fp, fpos_t * pos) __attribute__((__nonnull__(1, 2)));
int fsetpos(FILE * fp, const fpos_t * pos) __attribute__((__nonnull__(1, 2)));
FILE * popen(const char * command, const char * type) __yasc_attr(__malloc__(pclose, 1)) __attribute__((__nonnull__(1, 2)));
long fwrite(void * s, long sz, long n, FILE * fp) __attribute__((__nonnull__(4)));
void perror(const char * s);
int setvbuf(FILE * fp, char * buf, int mode, size_t size) __attribute__((__nonnull__(1)));
int fileno(FILE * fp) __attribute__((__nonnull__(1)));
int rename(const char * oldpath, const char * newpath) __attribute__((__nonnull__(1, 2)));
FILE * fmemopen(void * buf, size_t size, const char * mode) __yasc_attr(__malloc__(fclose, 1)) __attribute__((__nonnull__(3)));
void clearerr(FILE * fp) __attribute__((__nonnull__(1)));
char * tmpnam(char * buffer);
#define putc(c, fp) fputc(c, fp)
int snprintf(char dst[], size_t sz, char const * fmt, ...) __attribute__((__nonnull__(3)));
int vsnprintf(char dst[], size_t sz, char const * fmt, va_list ap) __attribute__((__nonnull__(3)));
int dprintf(int fildes, char const * format, ...) __yasc_attr(__yasc_discard__) __attribute__((__nonnull__(2)));
int vdprintf(int fildes, char const * format, va_list ap) __attribute__((__nonnull__(2)));
int renameat(int olddirfd, char const * oldpath, int newdirfd, char const * newpath) __attribute__((__nonnull__(2, 4)));
int renameat2(int olddirfd, char const * oldpath, int newdirfd, char const * newpath, unsigned int flags) __attribute__((__nonnull__(2, 4)));
FILE * fdopen(int fd, char const * mode) __attribute__((__nonnull__(2)));
int remove(char const * pathname) __attribute__((__nonnull__(1)));
#endif

#endif
