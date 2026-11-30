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

/* C header of yasc module fcntl (fcntl.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_FCNTL_H
#define YASC_MODULE_FCNTL_H
#include <sys/syscall.h>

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
#define FD_CLOEXEC 1
#define F_RDLCK 0
#define F_WRLCK 1
#define F_UNLCK 2
#define AT_FDCWD -100
#define AT_SYMLINK_NOFOLLOW 0x1
#define AT_NO_AUTOMOUNT 0x2
#define AT_REMOVEDIR 0x20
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
#pragma tcc yasc_constexpr FD_CLOEXEC
#pragma tcc yasc_constexpr F_RDLCK
#pragma tcc yasc_constexpr F_WRLCK
#pragma tcc yasc_constexpr F_UNLCK
#pragma tcc yasc_constexpr AT_FDCWD
#pragma tcc yasc_constexpr AT_SYMLINK_NOFOLLOW
#pragma tcc yasc_constexpr AT_NO_AUTOMOUNT
#pragma tcc yasc_constexpr AT_REMOVEDIR
#endif

#ifdef __YASC__
#pragma yasc import fcntl
#else
typedef struct fcntl_context {
  int fd;
  int op;
  ssize_t arg;
} fcntl_context;
struct flock {
  short l_type;
  short l_whence;
  off_t l_start;
  off_t l_len;
  pid_t l_pid;
};
int open(char const * pathname, int flags, ...) __attribute__((__nonnull__(1)));
int creat(char const * pathname, mode_t mode) __attribute__((__nonnull__(1)));
int openat(int dirfd, char const * pathname, int flags, ...) __attribute__((__nonnull__(2)));
int fcntl(int fd, int op, ...);
#endif

#endif
