// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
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

/* C header of yasc module fcntl (fcntl.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_FCNTL_H
#define YASC_MODULE_FCNTL_H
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

#ifndef YASC_MODULE_FCNTL_BLOCKS

#define O_RDONLY 00000
#define O_WRONLY 00001
#define O_RDWR 00002
#define O_ACCMODE 00003
#define O_CREAT 00100
#define O_EXCL 00200
#define O_NOCTTY 00400
#define O_TRUNC 01000
#define O_APPEND 02000
#define O_NONBLOCK 04000
#define O_SYNC 0010000
#define O_DSYNC 0010000
#define O_RSYNC 0010000
#define O_EXEC 010000000
#define O_SEARCH 010000000
#define O_TTY_INIT 020000000
#define O_CLOFORK 040000000
#define FASYNC 0020000
#define O_CLOEXEC 02000000
#if __arm__
#define O_DIRECTORY 0040000
#define O_NOFOLLOW 0100000
#define O_DIRECT 0200000
#define O_LARGEFILE 0400000
#else
#define O_DIRECT 0040000
#define O_LARGEFILE 0100000
#define O_DIRECTORY 0200000
#define O_NOFOLLOW 0400000
#endif
#define O_NOATIME 001000000
#define F_DUPFD 0
#define F_GETFD 1
#define F_SETFD 2
#define F_GETFL 3
#define F_SETFL 4
#define F_GETLK 5
#define F_SETLK 6
#define F_SETLKW 7
#define F_SETOWN 8
#define F_GETOWN 9
#define F_SETSIG 10
#define F_GETSIG 11
#define F_DUPFD_CLOEXEC 1030
#define F_DUPFD_CLOFORK 1031
#define F_OFD_GETLK 36
#define F_OFD_SETLK 37
#define F_OFD_SETLKW 38
#define F_SETOWN_EX 15
#define F_GETOWN_EX 16
#define F_OWNER_PID 1
#define F_OWNER_PGRP 2
#define FD_CLOEXEC 1
#define FD_CLOFORK 2
#define F_RDLCK 0
#define F_WRLCK 1
#define F_UNLCK 2
#define AT_FDCWD -100
#define AT_EACCESS 0x200
#define AT_SYMLINK_NOFOLLOW 0x1
#define AT_SYMLINK_FOLLOW 0x2
#define AT_REMOVEDIR 0x200
#define AT_NO_AUTOMOUNT 0x800
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#define POSIX_FADV_RANDOM 3
#define POSIX_FADV_SEQUENTIAL 4
#define POSIX_FADV_WILLNEED 5
#define POSIX_FADV_DONTNEED 0
#define POSIX_FADV_NOREUSE 1
#define POSIX_FADV_NORMAL 2
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr O_RDONLY
#pragma tcc yasc_constexpr O_WRONLY
#pragma tcc yasc_constexpr O_RDWR
#pragma tcc yasc_constexpr O_ACCMODE
#pragma tcc yasc_constexpr O_CREAT
#pragma tcc yasc_constexpr O_EXCL
#pragma tcc yasc_constexpr O_NOCTTY
#pragma tcc yasc_constexpr O_TRUNC
#pragma tcc yasc_constexpr O_APPEND
#pragma tcc yasc_constexpr O_NONBLOCK
#pragma tcc yasc_constexpr O_SYNC
#pragma tcc yasc_constexpr O_DSYNC
#pragma tcc yasc_constexpr O_RSYNC
#pragma tcc yasc_constexpr O_EXEC
#pragma tcc yasc_constexpr O_SEARCH
#pragma tcc yasc_constexpr O_TTY_INIT
#pragma tcc yasc_constexpr O_CLOFORK
#pragma tcc yasc_constexpr FASYNC
#pragma tcc yasc_constexpr O_CLOEXEC
#pragma tcc yasc_constexpr O_DIRECTORY
#pragma tcc yasc_constexpr O_NOFOLLOW
#pragma tcc yasc_constexpr O_DIRECT
#pragma tcc yasc_constexpr O_LARGEFILE
#pragma tcc yasc_constexpr O_NOATIME
#pragma tcc yasc_constexpr F_DUPFD
#pragma tcc yasc_constexpr F_GETFD
#pragma tcc yasc_constexpr F_SETFD
#pragma tcc yasc_constexpr F_GETFL
#pragma tcc yasc_constexpr F_SETFL
#pragma tcc yasc_constexpr F_GETLK
#pragma tcc yasc_constexpr F_SETLK
#pragma tcc yasc_constexpr F_SETLKW
#pragma tcc yasc_constexpr F_SETOWN
#pragma tcc yasc_constexpr F_GETOWN
#pragma tcc yasc_constexpr F_SETSIG
#pragma tcc yasc_constexpr F_GETSIG
#pragma tcc yasc_constexpr F_DUPFD_CLOEXEC
#pragma tcc yasc_constexpr F_DUPFD_CLOFORK
#pragma tcc yasc_constexpr F_OFD_GETLK
#pragma tcc yasc_constexpr F_OFD_SETLK
#pragma tcc yasc_constexpr F_OFD_SETLKW
#pragma tcc yasc_constexpr F_SETOWN_EX
#pragma tcc yasc_constexpr F_GETOWN_EX
#pragma tcc yasc_constexpr F_OWNER_PID
#pragma tcc yasc_constexpr F_OWNER_PGRP
#pragma tcc yasc_constexpr FD_CLOEXEC
#pragma tcc yasc_constexpr FD_CLOFORK
#pragma tcc yasc_constexpr F_RDLCK
#pragma tcc yasc_constexpr F_WRLCK
#pragma tcc yasc_constexpr F_UNLCK
#pragma tcc yasc_constexpr AT_FDCWD
#pragma tcc yasc_constexpr AT_EACCESS
#pragma tcc yasc_constexpr AT_SYMLINK_NOFOLLOW
#pragma tcc yasc_constexpr AT_SYMLINK_FOLLOW
#pragma tcc yasc_constexpr AT_REMOVEDIR
#pragma tcc yasc_constexpr AT_NO_AUTOMOUNT
#pragma tcc yasc_constexpr SEEK_SET
#pragma tcc yasc_constexpr SEEK_CUR
#pragma tcc yasc_constexpr SEEK_END
#pragma tcc yasc_constexpr POSIX_FADV_RANDOM
#pragma tcc yasc_constexpr POSIX_FADV_SEQUENTIAL
#pragma tcc yasc_constexpr POSIX_FADV_WILLNEED
#pragma tcc yasc_constexpr POSIX_FADV_DONTNEED
#pragma tcc yasc_constexpr POSIX_FADV_NOREUSE
#pragma tcc yasc_constexpr POSIX_FADV_NORMAL
#endif
#endif

#ifdef __YASC__
#pragma yasc import fcntl
#else
typedef uint16_t mode_t;
typedef intptr_t ssize_t;
typedef int32_t pid_t;
typedef signed long off_t;
#ifndef __yasc_def_fcntl_open_context
#define __yasc_def_fcntl_open_context
typedef struct open_context {
  const char * path;
  int flags;
  int mode;
  int fd;
} open_context;
#endif
#ifndef __yasc_def_fcntl_fcntl_context
#define __yasc_def_fcntl_fcntl_context
typedef struct fcntl_context {
  int fd;
  int op;
  ssize_t arg;
} fcntl_context;
#endif
#ifndef __yasc_def_fcntl_flock
#define __yasc_def_fcntl_flock
struct flock {
  short l_type;
  short l_whence;
  off_t l_start;
  off_t l_len;
  pid_t l_pid;
};
#endif
#ifndef __yasc_def_fcntl_f_owner_ex
#define __yasc_def_fcntl_f_owner_ex
struct f_owner_ex {
  int type;
  pid_t pid;
};
#endif
int open(char const * pathname, int flags, ...) __attribute__((__nonnull__(1)));
int creat(char const * pathname, mode_t mode) __attribute__((__nonnull__(1)));
int openat(int dirfd, char const * pathname, int flags, ...) __attribute__((__nonnull__(2)));
int fcntl(int fd, int op, ...);
__yasc_unimplemented("no advisory-IO hints") int posix_fadvise(int fd, off_t offset, off_t len, int advice);
__yasc_unimplemented("no space preallocation") int posix_fallocate(int fd, off_t offset, off_t len);
#endif

#endif
