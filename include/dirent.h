// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module dirent (dirent.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_DIRENT_H
#define YASC_MODULE_DIRENT_H
#include <sys/_attrs.h>

#define DT_BLK 1
#define DT_CHR 2
#define DT_DIR 3
#define DT_FIFO 4
#define DT_LNK 5
#define DT_REG 6
#define DT_SOCK 7
#define DT_UNKNOWN 0
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr DT_BLK
#pragma tcc yasc_constexpr DT_CHR
#pragma tcc yasc_constexpr DT_DIR
#pragma tcc yasc_constexpr DT_FIFO
#pragma tcc yasc_constexpr DT_LNK
#pragma tcc yasc_constexpr DT_REG
#pragma tcc yasc_constexpr DT_SOCK
#pragma tcc yasc_constexpr DT_UNKNOWN
#endif

#ifdef __YASC__
#pragma yasc import dirent
#else
struct dirent {
  unsigned long d_ino;
  unsigned long d_off;
  unsigned short d_reclen;
  unsigned char d_type;
  char d_name[256];
};
typedef struct __dirent_dir DIR;
int closedir(DIR * dir);
DIR * opendir(char const * path) __attribute__((__nonnull__(1)));
DIR * fdopendir(int fd);
struct dirent * readdir(DIR * dir) __attribute__((__nonnull__(1)));
#endif

#endif
