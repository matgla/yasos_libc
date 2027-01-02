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

/* C header of yasc module sys.mount (mount.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_MOUNT_H
#define YASC_MODULE_SYS_MOUNT_H

#ifndef YASC_MODULE_SYS_MOUNT_BLOCKS

#define MS_RDONLY 1
#define MS_NOSUID 2
#define MS_NODEV 4
#define MS_NOEXEC 8
#define MS_SYNCHRONOUS 16
#define MS_REMOUNT 32
#define MS_MANDLOCK 64
#define MS_DIRSYNC 128
#define MS_NOSYMFOLLOW 256
#define MS_NOATIME 1024
#define MS_NODIRATIME 2048
#define MS_BIND 4096
#define MS_MOVE 8192
#define MS_REC 16384
#define MS_SILENT 32768
#define MS_POSIXACL (1 << 16)
#define MS_UNBINDABLE (1 << 17)
#define MS_PRIVATE (1 << 18)
#define MS_SLAVE (1 << 19)
#define MS_SHARED (1 << 20)
#define MS_RELATIME (1 << 21)
#define MS_KERNMOUNT (1 << 22)
#define MS_I_VERSION (1 << 23)
#define MS_STRICTATIME (1 << 24)
#define MS_LAZYTIME (1 << 25)
#define MS_NOREMOTELOCK (1 << 27)
#define MS_NOSEC (1 << 28)
#define MS_BORN (1 << 29)
#define MS_ACTIVE (1 << 30)
#define MNT_FORCE 1
#define MNT_DETACH 2
#define MNT_EXPIRE 4
#define UMOUNT_NOFOLLOW 8
#define BLKROSET 0x125d
#define BLKROGET 0x125e
#define BLKRRPART 0x125f
#define BLKGETSIZE 0x1260
#define BLKFLSBUF 0x1261
#define BLKRASET 0x1262
#define BLKRAGET 0x1263
#define BLKSSZGET 0x1268
#define BLKBSZSET 0x40041271
#define MS_NOUSER (1U << 31)
#define MS_MGC_VAL 0xC0ED0000
#define MS_MGC_MSK 0xffff0000
#define BLKBSZGET 0x80041270
#define BLKGETSIZE64 0x80041272
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr MS_RDONLY
#pragma tcc yasc_constexpr MS_NOSUID
#pragma tcc yasc_constexpr MS_NODEV
#pragma tcc yasc_constexpr MS_NOEXEC
#pragma tcc yasc_constexpr MS_SYNCHRONOUS
#pragma tcc yasc_constexpr MS_REMOUNT
#pragma tcc yasc_constexpr MS_MANDLOCK
#pragma tcc yasc_constexpr MS_DIRSYNC
#pragma tcc yasc_constexpr MS_NOSYMFOLLOW
#pragma tcc yasc_constexpr MS_NOATIME
#pragma tcc yasc_constexpr MS_NODIRATIME
#pragma tcc yasc_constexpr MS_BIND
#pragma tcc yasc_constexpr MS_MOVE
#pragma tcc yasc_constexpr MS_REC
#pragma tcc yasc_constexpr MS_SILENT
#pragma tcc yasc_constexpr MS_POSIXACL
#pragma tcc yasc_constexpr MS_UNBINDABLE
#pragma tcc yasc_constexpr MS_PRIVATE
#pragma tcc yasc_constexpr MS_SLAVE
#pragma tcc yasc_constexpr MS_SHARED
#pragma tcc yasc_constexpr MS_RELATIME
#pragma tcc yasc_constexpr MS_KERNMOUNT
#pragma tcc yasc_constexpr MS_I_VERSION
#pragma tcc yasc_constexpr MS_STRICTATIME
#pragma tcc yasc_constexpr MS_LAZYTIME
#pragma tcc yasc_constexpr MS_NOREMOTELOCK
#pragma tcc yasc_constexpr MS_NOSEC
#pragma tcc yasc_constexpr MS_BORN
#pragma tcc yasc_constexpr MS_ACTIVE
#pragma tcc yasc_constexpr MNT_FORCE
#pragma tcc yasc_constexpr MNT_DETACH
#pragma tcc yasc_constexpr MNT_EXPIRE
#pragma tcc yasc_constexpr UMOUNT_NOFOLLOW
#pragma tcc yasc_constexpr BLKROSET
#pragma tcc yasc_constexpr BLKROGET
#pragma tcc yasc_constexpr BLKRRPART
#pragma tcc yasc_constexpr BLKGETSIZE
#pragma tcc yasc_constexpr BLKFLSBUF
#pragma tcc yasc_constexpr BLKRASET
#pragma tcc yasc_constexpr BLKRAGET
#pragma tcc yasc_constexpr BLKSSZGET
#pragma tcc yasc_constexpr BLKBSZSET
#pragma tcc yasc_constexpr MS_NOUSER
#pragma tcc yasc_constexpr MS_MGC_VAL
#pragma tcc yasc_constexpr MS_MGC_MSK
#pragma tcc yasc_constexpr BLKBSZGET
#pragma tcc yasc_constexpr BLKGETSIZE64
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.mount
#else
int mount(char const * source, char const * target, char const * filesystemtype, unsigned long mountflags, void const * data) __attribute__((__nonnull__(2)));
int umount(char const * target) __attribute__((__nonnull__(1)));
int umount2(char const * target, int flags) __attribute__((__nonnull__(1)));
#endif

#endif
