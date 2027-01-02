// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module sys._time (_time.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS__TIME_H
#define YASC_MODULE_SYS__TIME_H
#include <sys/types.h>

#ifndef YASC_MODULE_SYS__TIME_BLOCKS

#define CLOCK_REALTIME 1
#define CLOCK_MONOTONIC 2
#define CLOCK_PROCESS_CPUTIME_ID 3
#define CLOCK_THREAD_CPUTIME_ID 4
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr CLOCK_REALTIME
#pragma tcc yasc_constexpr CLOCK_MONOTONIC
#pragma tcc yasc_constexpr CLOCK_PROCESS_CPUTIME_ID
#pragma tcc yasc_constexpr CLOCK_THREAD_CPUTIME_ID
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys._time
#else
#ifndef __yasc_def_sys__time_timeval
#define __yasc_def_sys__time_timeval
typedef struct timeval {
  time_t tv_sec;
  suseconds_t tv_usec;
} timeval;
#endif
#ifndef __yasc_def_sys__time_timezone
#define __yasc_def_sys__time_timezone
struct timezone {
  int tz_minuteswest;
  int tz_dsttime;
};
#endif
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
typedef int clockid_t;
#endif

#endif
