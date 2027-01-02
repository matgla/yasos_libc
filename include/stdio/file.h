// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdio.file (file.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDIO_FILE_H
#define YASC_MODULE_STDIO_FILE_H

#ifndef YASC_MODULE_STDIO_FILE_BLOCKS

#define __STDC_VERSION_STDIO_H__ 202311L
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define _IONBF 1
#define _IOLBF 2
#define _IOFBF 0
#define FILENAME_MAX 128
#define FOPEN_MAX 16
#define STDIO_OBUF_LAZY (-1)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr __STDC_VERSION_STDIO_H__
#pragma tcc yasc_constexpr SEEK_SET
#pragma tcc yasc_constexpr SEEK_CUR
#pragma tcc yasc_constexpr SEEK_END
#pragma tcc yasc_constexpr _IONBF
#pragma tcc yasc_constexpr _IOLBF
#pragma tcc yasc_constexpr _IOFBF
#pragma tcc yasc_constexpr FILENAME_MAX
#pragma tcc yasc_constexpr FOPEN_MAX
#pragma tcc yasc_constexpr STDIO_OBUF_LAZY
#endif
#endif

#ifdef __YASC__
#pragma yasc import stdio.file
#else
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
#endif

#endif
