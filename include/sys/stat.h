// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module sys.stat (stat.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_STAT_H
#define YASC_MODULE_SYS_STAT_H
#include <sys/time.h>
#include <sys/types.h>
#include <sys/_attrs.h>

#ifndef YASC_MODULE_SYS_STAT_BLOCKS

#define S_IRWXU 00700
#define S_IRUSR 00400
#define S_IWUSR 00200
#define S_IXUSR 00100
#define S_IRWXG 00070
#define S_IRGRP 00040
#define S_IWGRP 00020
#define S_IXGRP 00010
#define S_IRWXO 00007
#define S_IROTH 00004
#define S_IWOTH 00002
#define S_IXOTH 00001
#define S_IFMT 0170000
#define S_IFSOCK 0140000
#define S_IFLNK 0120000
#define S_IFREG 0100000
#define S_IFBLK 0060000
#define S_IFDIR 0040000
#define S_IFCHR 0020000
#define S_IFIFO 0010000
#define S_ISUID 0004000
#define S_ISGID 0002000
#define S_ISVTX 0001000
#define UTIME_NOW ((1l << 30) - 1l)
#define UTIME_OMIT ((1l << 30) - 2l)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr S_IRWXU
#pragma tcc yasc_constexpr S_IRUSR
#pragma tcc yasc_constexpr S_IWUSR
#pragma tcc yasc_constexpr S_IXUSR
#pragma tcc yasc_constexpr S_IRWXG
#pragma tcc yasc_constexpr S_IRGRP
#pragma tcc yasc_constexpr S_IWGRP
#pragma tcc yasc_constexpr S_IXGRP
#pragma tcc yasc_constexpr S_IRWXO
#pragma tcc yasc_constexpr S_IROTH
#pragma tcc yasc_constexpr S_IWOTH
#pragma tcc yasc_constexpr S_IXOTH
#pragma tcc yasc_constexpr S_IFMT
#pragma tcc yasc_constexpr S_IFSOCK
#pragma tcc yasc_constexpr S_IFLNK
#pragma tcc yasc_constexpr S_IFREG
#pragma tcc yasc_constexpr S_IFBLK
#pragma tcc yasc_constexpr S_IFDIR
#pragma tcc yasc_constexpr S_IFCHR
#pragma tcc yasc_constexpr S_IFIFO
#pragma tcc yasc_constexpr S_ISUID
#pragma tcc yasc_constexpr S_ISGID
#pragma tcc yasc_constexpr S_ISVTX
#pragma tcc yasc_constexpr UTIME_NOW
#pragma tcc yasc_constexpr UTIME_OMIT
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.stat
#else
#ifndef __yasc_def_sys_stat_stat
#define __yasc_def_sys_stat_stat
struct stat {
  uint32_t st_dev;
  unsigned long st_ino;
  uint16_t st_mode;
  uint16_t st_nlink;
  uint16_t st_uid;
  uint16_t st_gid;
  uint32_t st_rdev;
  unsigned long st_size;
  unsigned long st_blksize;
  unsigned long st_blocks;
  struct timespec st_atim;
  struct timespec st_mtim;
  struct timespec st_ctim;
};
#define st_atime st_atim.tv_sec
#define st_mtime st_mtim.tv_sec
#define st_ctime st_ctim.tv_sec
#endif
int stat(char const * file, struct stat * buf) __attribute__((__nonnull__(1, 2)));
int fstat(int fd, struct stat * buf) __attribute__((__nonnull__(2)));
int lstat(char const * file, struct stat * buf) __attribute__((__nonnull__(1, 2)));
int chmod(char const * file, int mode) __attribute__((__nonnull__(1)));
int fchmod(int fd, int mode);
int fchmodat(int dirfd, char const * pathname, int mode, int flags);
int umask(int mask);
int mkdir(char const * path, int mode) __attribute__((__nonnull__(1)));
int mknod(char const * path, int mode, int dev) __attribute__((__nonnull__(1)));
int mkfifo(char const * path, int mode) __attribute__((__nonnull__(1)));
int fstatat(int dirfd, char const * path, struct stat * buf, int flag) __attribute__((__nonnull__(2, 3)));
int mkdirat(int dirfd, char const * pathname, mode_t mode) __attribute__((__nonnull__(2)));
int mknodat(int dirfd, char const * pathname, mode_t mode, dev_t dev) __attribute__((__nonnull__(2)));
int utimensat(int dirfd, char const * pathname, struct timespec const times[], int flags);
int futimens(int fd, struct timespec const times[]);
#define S_ISLNK(m) ((((unsigned short)(m)) & S_IFMT) == S_IFLNK)
#define S_ISREG(m) ((((unsigned short)(m)) & S_IFMT) == S_IFREG)
#define S_ISDIR(m) ((((unsigned short)(m)) & S_IFMT) == S_IFDIR)
#define S_ISCHR(m) ((((unsigned short)(m)) & S_IFMT) == S_IFCHR)
#define S_ISBLK(m) ((((unsigned short)(m)) & S_IFMT) == S_IFBLK)
#define S_ISFIFO(m) ((((unsigned short)(m)) & S_IFMT) == S_IFIFO)
#define S_ISSOCK(m) ((((unsigned short)(m)) & S_IFMT) == S_IFSOCK)
#endif

#endif
