// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module unistd.fs (fs.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_UNISTD_FS_H
#define YASC_MODULE_UNISTD_FS_H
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

#ifndef YASC_MODULE_UNISTD_FS_BLOCKS


#define R_OK 4
#define W_OK 2
#define X_OK 1
#define F_OK 0
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr R_OK
#pragma tcc yasc_constexpr W_OK
#pragma tcc yasc_constexpr X_OK
#pragma tcc yasc_constexpr F_OK
#endif
#endif

#ifdef __YASC__
#pragma yasc import unistd.fs
#else
typedef __SIZE_TYPE__ size_t;
typedef uint16_t gid_t;
typedef uint16_t uid_t;
typedef intptr_t ssize_t;
typedef signed long off_t;
int access(char const * name, int mode) __attribute__((__nonnull__(1)));
char * getcwd(char buf[], size_t size);
int chdir(char const * path) __attribute__((__nonnull__(1)));
int fchdir(int fd);
int fsync(int fd);
int fdatasync(int fd);
int faccessat(int dirfd, char const * pathname, int mode, int flags) __attribute__((__nonnull__(2)));
int truncate(char const * path, off_t length) __attribute__((__nonnull__(1)));
int link(char const * oldpath, char const * newpath) __attribute__((__nonnull__(1, 2)));
int linkat(int olddirfd, char const * oldpath, int newdirfd, char const * newpath, int flags) __attribute__((__nonnull__(2, 4)));
int symlink(char const * target, char const * linkpath) __attribute__((__nonnull__(1, 2)));
int symlinkat(char const * target, int newdirfd, char const * linkpath) __attribute__((__nonnull__(1, 3)));
ssize_t readlink(char const * pathname, char buf[], size_t bufsiz) __attribute__((__nonnull__(1, 2)));
ssize_t readlinkat(int dirfd, char const * pathname, char buf[], size_t bufsiz) __attribute__((__nonnull__(2, 3)));
int unlink(char const * pathname) __attribute__((__nonnull__(1)));
int unlinkat(int dirfd, char const * pathname, int flags) __attribute__((__nonnull__(2)));
int rmdir(char const * pathname) __attribute__((__nonnull__(1)));
int chown(char const * path, uid_t owner, gid_t group) __attribute__((__nonnull__(1)));
int fchown(int fd, uid_t owner, gid_t group);
int lchown(char const * path, uid_t owner, gid_t group) __attribute__((__nonnull__(1)));
int fchownat(int dirfd, char const * pathname, uid_t owner, gid_t group, int flags);
void sync(void);
__yasc_unimplemented("no change of root directory") int chroot(char const * path) __attribute__((__nonnull__(1)));
#endif

#endif
