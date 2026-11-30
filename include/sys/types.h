// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module sys.types (types.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_TYPES_H
#define YASC_MODULE_SYS_TYPES_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

#ifdef __YASC__
#pragma yasc import sys.types
#else
typedef uint32_t dev_t;
typedef uint16_t gid_t;
typedef uint16_t mode_t;
typedef uint16_t nlink_t;
typedef uint16_t uid_t;
typedef intptr_t ssize_t;
typedef long time_t;
typedef long suseconds_t;
typedef long useconds_t;
typedef int32_t pid_t;
typedef signed long off_t;
typedef long long off64_t;
typedef signed long ino_t;
typedef uint32_t uid32_t;
typedef uint32_t gid32_t;
typedef long fpos_t;
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned long long u_quad_t;
typedef unsigned long fsblkcnt_t;
typedef unsigned long fsfilcnt_t;
typedef int32_t id_t;
typedef int32_t key_t;
typedef unsigned long pthread_t;
typedef unsigned int pthread_key_t;
typedef struct pthread_once {
  int __done;
} pthread_once_t;
typedef struct pthread_attr {
  long __data[8];
} pthread_attr_t;
typedef struct pthread_mutex {
  long __data[6];
} pthread_mutex_t;
typedef struct pthread_mutexattr {
  int __flags;
} pthread_mutexattr_t;
typedef struct pthread_cond {
  long __data[4];
} pthread_cond_t;
typedef struct pthread_condattr {
  int __flags;
} pthread_condattr_t;
typedef struct pthread_rwlock {
  long __data[6];
} pthread_rwlock_t;
typedef struct pthread_rwlockattr {
  int __flags;
} pthread_rwlockattr_t;
typedef struct pthread_barrier {
  long __data[4];
} pthread_barrier_t;
typedef struct pthread_barrierattr {
  int __flags;
} pthread_barrierattr_t;
typedef volatile int pthread_spinlock_t;
#endif

#endif
