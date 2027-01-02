// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>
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

/* sys._time: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module sys.resource (resource.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_RESOURCE_H
#define YASC_MODULE_SYS_RESOURCE_H
#include <sys/types.h>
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

#ifndef YASC_MODULE_SYS_RESOURCE_BLOCKS


#define PRIO_PROCESS 0
#define PRIO_PGRP 1
#define PRIO_USER 2
#define RUSAGE_SELF 1
#define RUSAGE_CHILDREN 2
#define RLIMIT_CPU 0
#define RLIMIT_FSIZE 1
#define RLIMIT_DATA 2
#define RLIMIT_STACK 3
#define RLIMIT_CORE 4
#define RLIMIT_RSS 5
#define RLIMIT_NPROC 6
#define RLIMIT_NOFILE 7
#define RLIMIT_MEMLOCK 8
#define RLIMIT_AS 9
#define RLIMIT_LOCKS 10
#define RLIMIT_SIGPENDING 11
#define RLIMIT_MSGQUEUE 12
#define RLIMIT_NICE 13
#define RLIMIT_RTPRIO 14
#define RLIMIT_RTTIME 15
#define RLIM_NLIMITS 16
#define RLIM_INFINITY (~0ULL)
#define RLIM_SAVED_MAX (~0ULL)
#define RLIM_SAVED_CUR (~0ULL)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr PRIO_PROCESS
#pragma tcc yasc_constexpr PRIO_PGRP
#pragma tcc yasc_constexpr PRIO_USER
#pragma tcc yasc_constexpr RUSAGE_SELF
#pragma tcc yasc_constexpr RUSAGE_CHILDREN
#pragma tcc yasc_constexpr RLIMIT_CPU
#pragma tcc yasc_constexpr RLIMIT_FSIZE
#pragma tcc yasc_constexpr RLIMIT_DATA
#pragma tcc yasc_constexpr RLIMIT_STACK
#pragma tcc yasc_constexpr RLIMIT_CORE
#pragma tcc yasc_constexpr RLIMIT_RSS
#pragma tcc yasc_constexpr RLIMIT_NPROC
#pragma tcc yasc_constexpr RLIMIT_NOFILE
#pragma tcc yasc_constexpr RLIMIT_MEMLOCK
#pragma tcc yasc_constexpr RLIMIT_AS
#pragma tcc yasc_constexpr RLIMIT_LOCKS
#pragma tcc yasc_constexpr RLIMIT_SIGPENDING
#pragma tcc yasc_constexpr RLIMIT_MSGQUEUE
#pragma tcc yasc_constexpr RLIMIT_NICE
#pragma tcc yasc_constexpr RLIMIT_RTPRIO
#pragma tcc yasc_constexpr RLIMIT_RTTIME
#pragma tcc yasc_constexpr RLIM_NLIMITS
#pragma tcc yasc_constexpr RLIM_INFINITY
#pragma tcc yasc_constexpr RLIM_SAVED_MAX
#pragma tcc yasc_constexpr RLIM_SAVED_CUR
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.resource
#else
#ifndef __yasc_def_sys__time_timeval
#define __yasc_def_sys__time_timeval
typedef struct timeval {
  time_t tv_sec;
  suseconds_t tv_usec;
} timeval;
#endif
typedef int32_t pid_t;
typedef int32_t id_t;
typedef unsigned long long rlim_t;
#ifndef __yasc_def_sys_resource_rlimit
#define __yasc_def_sys_resource_rlimit
typedef struct rlimit {
  rlim_t rlim_cur;
  rlim_t rlim_max;
} rlimit;
#endif
#ifndef __yasc_def_sys_resource_rusage
#define __yasc_def_sys_resource_rusage
typedef struct rusage {
  struct timeval ru_utime;
  struct timeval ru_stime;
  long ru_maxrss;
  long ru_ixrss;
} rusage;
#endif
__yasc_unimplemented("the kernel has no process priorities yet") int getpriority(int which, id_t who);
__yasc_unimplemented("the kernel has no process priorities yet") int setpriority(int which, id_t who, int value);
__yasc_unimplemented("the kernel does not report resource usage") int getrusage(int who, struct rusage * usage) __attribute__((__nonnull__(2)));
int getrlimit(int resource, struct rlimit * old_limit) __attribute__((__nonnull__(2)));
int setrlimit(int resource, struct rlimit const * new_limit) __attribute__((__nonnull__(2)));
int prlimit(pid_t pid, int resource, struct rlimit const * new_limit, struct rlimit * old_limit);
#endif

#endif
