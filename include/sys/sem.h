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

/* C header of yasc module sys.sem (sem.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_SEM_H
#define YASC_MODULE_SYS_SEM_H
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

#ifndef YASC_MODULE_SYS_SEM_BLOCKS


#define SEM_UNDO 010000
#define GETPID 11
#define GETVAL 12
#define GETALL 13
#define GETNCNT 14
#define GETZCNT 15
#define SETVAL 16
#define SETALL 17
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr SEM_UNDO
#pragma tcc yasc_constexpr GETPID
#pragma tcc yasc_constexpr GETVAL
#pragma tcc yasc_constexpr GETALL
#pragma tcc yasc_constexpr GETNCNT
#pragma tcc yasc_constexpr GETZCNT
#pragma tcc yasc_constexpr SETVAL
#pragma tcc yasc_constexpr SETALL
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.sem
#else
typedef __SIZE_TYPE__ size_t;
typedef long time_t;
typedef int32_t pid_t;
typedef int32_t key_t;
#ifndef __yasc_def_sys_sem_semid_ds
#define __yasc_def_sys_sem_semid_ds
struct semid_ds {
  struct ipc_perm sem_perm;
  unsigned short sem_nsems;
  time_t sem_otime;
  time_t sem_ctime;
};
#endif
#ifndef __yasc_def_sys_sem_sembuf
#define __yasc_def_sys_sem_sembuf
struct sembuf {
  unsigned short sem_num;
  short sem_op;
  short sem_flg;
};
#endif
__yasc_unimplemented("the kernel has no System V IPC") int semget(key_t key, int nsems, int semflg);
__yasc_unimplemented("the kernel has no System V IPC") int semctl(int semid, int semnum, int cmd, ...);
__yasc_unimplemented("the kernel has no System V IPC") int semop(int semid, struct sembuf sops[], size_t nsops) __attribute__((__nonnull__(2)));
#endif

#endif
