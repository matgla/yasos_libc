// Copyright (c) 2025 Mateusz Stadnik <matgla@live.com>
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

/* C header of yasc module internal.syscall.fs (fs.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_INTERNAL_SYSCALL_FS_H
#define YASC_MODULE_INTERNAL_SYSCALL_FS_H
#include <private/internal/syscall/__core.h>

#ifndef YASC_MODULE_INTERNAL_SYSCALL_FS_BLOCKS

#define RENAME_NOREPLACE (1 << 0)
#define RENAME_EXCHANGE (1 << 1)
#define RENAME_WHITEOUT (1 << 2)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr RENAME_NOREPLACE
#pragma tcc yasc_constexpr RENAME_EXCHANGE
#pragma tcc yasc_constexpr RENAME_WHITEOUT
#endif
#endif

#ifdef __YASC__
#pragma yasc import internal.syscall.fs
#else
struct stat;
struct dirent;
struct timespec;
struct statvfs;
#ifndef __yasc_def_internal_syscall_fs_stat_context
#define __yasc_def_internal_syscall_fs_stat_context
typedef struct stat_context {
  const char * pathname;
  struct stat * statbuf;
  int fd;
  uint8_t follow_links;
} stat_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_fstat_context
#define __yasc_def_internal_syscall_fs_fstat_context
typedef struct fstat_context {
  int fd;
  struct stat * buf;
} fstat_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_statvfs_context
#define __yasc_def_internal_syscall_fs_statvfs_context
typedef struct statvfs_context {
  const char * path;
  int fd;
  struct statvfs * buf;
} statvfs_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_getdents_context
#define __yasc_def_internal_syscall_fs_getdents_context
typedef struct getdents_context {
  int fd;
  struct dirent * dirp;
  size_t count;
  ssize_t * result;
} getdents_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_mkdir_context
#define __yasc_def_internal_syscall_fs_mkdir_context
typedef struct mkdir_context {
  const char * path;
  mode_t mode;
  int fd;
} mkdir_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_link_context
#define __yasc_def_internal_syscall_fs_link_context
typedef struct link_context {
  int olddirfd;
  const char * oldpath;
  int newdirfd;
  const char * newpath;
  int flags;
} link_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_symlink_context
#define __yasc_def_internal_syscall_fs_symlink_context
typedef struct symlink_context {
  const char * target;
  int dirfd;
  const char * linkpath;
} symlink_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_readlink_context
#define __yasc_def_internal_syscall_fs_readlink_context
typedef struct readlink_context {
  const char * pathname;
  char * buf;
  size_t bufsiz;
  int fd;
} readlink_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_rename_context
#define __yasc_def_internal_syscall_fs_rename_context
typedef struct rename_context {
  int olddirfd;
  const char * oldpath;
  int newdirfd;
  const char * newpath;
  unsigned int flags;
} rename_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_unlink_context
#define __yasc_def_internal_syscall_fs_unlink_context
typedef struct unlink_context {
  int dirfd;
  const char * pathname;
  int flags;
} unlink_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_remove_context
#define __yasc_def_internal_syscall_fs_remove_context
typedef struct remove_context {
  const char * pathname;
} remove_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_realpath_context
#define __yasc_def_internal_syscall_fs_realpath_context
typedef struct realpath_context {
  const char * path;
  char * resolved_path;
} realpath_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_access_context
#define __yasc_def_internal_syscall_fs_access_context
typedef struct access_context {
  const char * pathname;
  int mode;
  int dirfd;
  int flags;
} access_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_utimensat_context
#define __yasc_def_internal_syscall_fs_utimensat_context
typedef struct utimensat_context {
  const char * pathname;
  const struct timespec * times;
  int fd;
  int flags;
} utimensat_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_chmod_context
#define __yasc_def_internal_syscall_fs_chmod_context
typedef struct chmod_context {
  const char * path;
  int fd;
  mode_t mode;
  int flags;
} chmod_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_chown_context
#define __yasc_def_internal_syscall_fs_chown_context
typedef struct chown_context {
  const char * path;
  int fd;
  uid_t uid;
  gid_t gid;
  int flags;
} chown_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_mount_context
#define __yasc_def_internal_syscall_fs_mount_context
typedef struct mount_context {
  const char * source;
  const char * target;
  const char * filesystemtype;
  unsigned long mountflags;
  const void * data;
} mount_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_umount_context
#define __yasc_def_internal_syscall_fs_umount_context
typedef struct umount_context {
  const char * target;
  int flags;
} umount_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_getcwd_context
#define __yasc_def_internal_syscall_fs_getcwd_context
typedef struct getcwd_context {
  char * buf;
  size_t size;
  char * * result;
} getcwd_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_chdir_context
#define __yasc_def_internal_syscall_fs_chdir_context
typedef struct chdir_context {
  const char * path;
} chdir_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_fchdir_context
#define __yasc_def_internal_syscall_fs_fchdir_context
typedef struct fchdir_context {
  int fd;
} fchdir_context;
#endif
#endif

#endif
