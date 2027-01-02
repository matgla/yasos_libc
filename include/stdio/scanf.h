// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdio.scanf (scanf.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDIO_SCANF_H
#define YASC_MODULE_STDIO_SCANF_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

#ifndef YASC_MODULE_STDIO_SCANF_BLOCKS



#endif

#ifdef __YASC__
#pragma yasc import stdio.scanf
#else
typedef __builtin_va_list va_list;
typedef __SIZE_TYPE__ size_t;
typedef intptr_t ssize_t;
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
#endif

#endif
