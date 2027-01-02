// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module unistd.io (io.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_UNISTD_IO_H
#define YASC_MODULE_UNISTD_IO_H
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

#ifndef YASC_MODULE_UNISTD_IO_BLOCKS


#define SEEK_DATA 3
#define SEEK_HOLE 4
#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2
#define F_ULOCK 0
#define F_LOCK 1
#define F_TLOCK 2
#define F_TEST 3
#define POSIX_CLOSE_RESTART 0
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr SEEK_DATA
#pragma tcc yasc_constexpr SEEK_HOLE
#pragma tcc yasc_constexpr STDIN_FILENO
#pragma tcc yasc_constexpr STDOUT_FILENO
#pragma tcc yasc_constexpr STDERR_FILENO
#pragma tcc yasc_constexpr F_ULOCK
#pragma tcc yasc_constexpr F_LOCK
#pragma tcc yasc_constexpr F_TLOCK
#pragma tcc yasc_constexpr F_TEST
#pragma tcc yasc_constexpr POSIX_CLOSE_RESTART
#endif
#endif

#ifdef __YASC__
#pragma yasc import unistd.io
#else
typedef __SIZE_TYPE__ size_t;
typedef intptr_t ssize_t;
typedef signed long off_t;
typedef long long off64_t;
int close(int fd);
ssize_t read(int fd, void * buf, size_t n);
ssize_t write(int fd, void const * buf, size_t n);
off_t lseek(int fd, off_t offset, int whence);
off64_t lseek64(int fd, off64_t offset, int whence);
ssize_t pread(int fd, void * buf, size_t n, off_t offset);
ssize_t pwrite(int fd, void const * buf, size_t n, off_t offset);
int pipe(int fds[2]) __attribute__((__nonnull__(1)));
int pipe2(int fds[2], int flags) __attribute__((__nonnull__(1)));
int dup(int fd);
int dup2(int fd, int fd2);
int dup3(int fd, int fd2, int flags);
int posix_close(int fd, int flag);
int ftruncate(int fd, off_t length);
__yasc_unimplemented("no record locks") int lockf(int fd, int cmd, off_t len);
#endif

#endif
