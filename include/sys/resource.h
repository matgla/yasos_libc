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

/* C header of yasc module sys.resource (resource.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_RESOURCE_H
#define YASC_MODULE_SYS_RESOURCE_H
#include <sys/time.h>
#include <sys/types.h>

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
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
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
#endif

#ifdef __YASC__
#pragma yasc import sys.resource
#else
typedef unsigned long long rlim_t;
typedef struct rlimit {
  rlim_t rlim_cur;
  rlim_t rlim_max;
} rlimit;
typedef struct rusage {
  struct timeval ru_utime;
  struct timeval ru_stime;
  long ru_maxrss;
  long ru_ixrss;
} rusage;
int getrusage(int who, struct rusage * usage) __attribute__((__nonnull__(2)));
int getrlimit(int resource, struct rlimit * old_limit) __attribute__((__nonnull__(2)));
int setrlimit(int resource, struct rlimit const * new_limit) __attribute__((__nonnull__(2)));
int prlimit(pid_t pid, int resource, struct rlimit const * new_limit, struct rlimit * old_limit);
#endif

#endif
