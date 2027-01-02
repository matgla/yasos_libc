// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>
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

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module sys.shm (shm.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_SHM_H
#define YASC_MODULE_SYS_SHM_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>
#include <sys/ipc.h>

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

#ifndef YASC_MODULE_SYS_SHM_BLOCKS



#define SHM_RDONLY 010000
#define SHM_RND 020000
#define SHMLBA 4096
#define SHM_FAILED ((void *)-1)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr SHM_RDONLY
#pragma tcc yasc_constexpr SHM_RND
#pragma tcc yasc_constexpr SHMLBA
#pragma tcc yasc_constexpr SHM_FAILED
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.shm
#else
typedef __SIZE_TYPE__ size_t;
#if __x86_64__
typedef long intptr_t;
#else
typedef int intptr_t;
#endif
typedef long time_t;
typedef int32_t pid_t;
typedef int32_t key_t;
typedef unsigned short shmatt_t;
#ifndef __yasc_def_sys_shm_shmid_ds
#define __yasc_def_sys_shm_shmid_ds
struct shmid_ds {
  struct ipc_perm shm_perm;
  size_t shm_segsz;
  pid_t shm_lpid;
  pid_t shm_cpid;
  shmatt_t shm_nattch;
  time_t shm_atime;
  time_t shm_dtime;
  time_t shm_ctime;
};
#endif
__yasc_unimplemented("the kernel has no System V IPC") int shmget(key_t key, size_t size, int shmflg);
__yasc_unimplemented("the kernel has no System V IPC") int shmctl(int shmid, int cmd, struct shmid_ds * buf);
__yasc_unimplemented("the kernel has no System V IPC") void * shmat(int shmid, void const * shmaddr, int shmflg);
__yasc_unimplemented("the kernel has no System V IPC") int shmdt(void const * shmaddr) __attribute__((__nonnull__(1)));
#endif

#endif
