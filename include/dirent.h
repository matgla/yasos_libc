// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module dirent (dirent.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_DIRENT_H
#define YASC_MODULE_DIRENT_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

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

#ifndef YASC_MODULE_DIRENT_BLOCKS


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
#endif

#ifdef __YASC__
#pragma yasc import dirent
#else
typedef __SIZE_TYPE__ size_t;
typedef intptr_t ssize_t;
typedef signed long ino_t;
typedef unsigned short reclen_t;
#ifndef __yasc_def_dirent_dirent
#define __yasc_def_dirent_dirent
struct dirent {
  ino_t d_ino;
  unsigned long d_off;
  unsigned short d_reclen;
  unsigned char d_type;
  char d_name[256];
};
#endif
#ifndef __yasc_def_dirent_posix_dent
#define __yasc_def_dirent_posix_dent
struct posix_dent {
  ino_t d_ino;
  reclen_t d_reclen;
  unsigned char d_type;
  char d_name[];
};
#endif
typedef struct __dirent_dir DIR;
int closedir(DIR * dir);
DIR * opendir(char const * path) __attribute__((__nonnull__(1)));
DIR * fdopendir(int fd);
struct dirent * readdir(DIR * dir) __attribute__((__nonnull__(1)));
__yasc_unimplemented("*result would borrow the out parameter entry") int readdir_r(DIR * dir, struct dirent * entry, struct dirent * * result) __attribute__((__nonnull__(1, 2, 3)));
void rewinddir(DIR * dir) __attribute__((__nonnull__(1)));
int dirfd(DIR const * dir);
__yasc_unimplemented("kernel records have no posix_dent layout") ssize_t posix_getdents(int fd, void * buf, size_t nbyte) __attribute__((__nonnull__(2)));
__yasc_unimplemented("directory positions are not kept") long telldir(DIR const * dir) __attribute__((__nonnull__(1)));
__yasc_unimplemented("directory positions are not kept") void seekdir(DIR const * dir, long loc) __attribute__((__nonnull__(1)));
__yasc_unimplemented("no directory sorting yet") int scandir(char const * path, struct dirent * * * namelist, int(* sel) (struct dirent const *), int(* compar) (const struct dirent * * a, const struct dirent * * b)) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("no directory sorting yet") int alphasort(const struct dirent * * a, const struct dirent * * b) __attribute__((__nonnull__(1, 2)));
#endif

#endif
