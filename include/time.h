// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* locale: */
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

/* signal: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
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

/* time.clock: */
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

/* time.timer: */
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

/* C header of yasc module time (time.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_TIME_H
#define YASC_MODULE_TIME_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>
#include <sys/types.h>
#include <stddef.h>
#include <sys/types.h>
#include <sys/_time.h>
#include <sys/ucontext.h>
#include <signal.h>
#include <locale.h>
#include <sys/time.h>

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





#define CLOCKS_PER_SEC 1000000L
#define TIME_UTC 1

#define TIMER_ABSTIME 1
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr CLOCKS_PER_SEC
#pragma tcc yasc_constexpr TIME_UTC
#pragma tcc yasc_constexpr TIMER_ABSTIME
#endif

#ifdef __YASC__
#pragma yasc import time
#else
typedef __SIZE_TYPE__ size_t;
typedef long time_t;
typedef int32_t pid_t;
typedef int timer_t;
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
typedef int clockid_t;
typedef unsigned char locale_t;
#ifndef __yasc_def_signal_sigval
#define __yasc_def_signal_sigval
union sigval {
  int sival_int;
  void * sival_ptr;
};
#endif
#ifndef __yasc_def_signal_sigevent
#define __yasc_def_signal_sigevent
struct sigevent {
  int sigev_notify;
  int sigev_signo;
  union sigval sigev_value;
  void(* sigev_notify_function) (union sigval);
  pthread_attr_t * sigev_notify_attributes;
};
#endif
typedef long clock_t;
clock_t clock(void);
int clock_gettime(clockid_t clockid, struct timespec * res) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the clock\'s resolution is not known") int clock_getres(clockid_t clockid, struct timespec * res);
__yasc_unimplemented("use settimeofday()") int clock_settime(clockid_t clockid, struct timespec const * tp) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there are no CPU-time clocks") int clock_getcpuclockid(pid_t pid, clockid_t * clock_id) __attribute__((__nonnull__(2)));
time_t time(time_t * timep);
__yasc_unimplemented("use clock_gettime()") int timespec_get(struct timespec * ts, int base) __attribute__((__nonnull__(1)));
__yasc_unimplemented("subtract the time_t values") double difftime(time_t time1, time_t time0);
int nanosleep(struct timespec const * req, struct timespec * rem) __attribute__((__nonnull__(1)));
__yasc_unimplemented("use nanosleep()") int clock_nanosleep(clockid_t clockid, int flags, struct timespec const * rqtp, struct timespec * rmtp) __attribute__((__nonnull__(3)));
#ifndef __yasc_def_time_timer_itimerspec
#define __yasc_def_time_timer_itimerspec
struct itimerspec {
  struct timespec it_interval;
  struct timespec it_value;
};
#endif
__yasc_unimplemented("the kernel has no per-process timers") int timer_create(clockid_t clockid, struct sigevent * evp, timer_t * timerid) __attribute__((__nonnull__(3)));
__yasc_unimplemented("the kernel has no per-process timers") int timer_delete(timer_t timerid);
__yasc_unimplemented("the kernel has no per-process timers") int timer_getoverrun(timer_t timerid);
__yasc_unimplemented("the kernel has no per-process timers") int timer_gettime(timer_t timerid, struct itimerspec * value) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the kernel has no per-process timers") int timer_settime(timer_t timerid, int flags, struct itimerspec const * value, struct itimerspec * ovalue) __attribute__((__nonnull__(3)));
#ifndef __yasc_def_time_zone_tm
#define __yasc_def_time_zone_tm
struct tm {
  int tm_sec;
  int tm_min;
  int tm_hour;
  int tm_mday;
  int tm_mon;
  int tm_year;
  int tm_wday;
  int tm_yday;
  int tm_isdst;
  long tm_gmtoff;
  const char * tm_zone;
};
#endif
extern long timezone;
extern int daylight;
extern char * tzname[2];
void tzset(void);
struct tm * localtime(time_t const * timep) __attribute__((__nonnull__(1)));
struct tm * localtime_r(time_t const * timer, struct tm * result) __attribute__((__nonnull__(1, 2)));
struct tm * gmtime(time_t const * timep) __attribute__((__nonnull__(1)));
struct tm * gmtime_r(time_t const * timer, struct tm * result) __attribute__((__nonnull__(1, 2)));
time_t mktime(struct tm * tm) __attribute__((__nonnull__(1)));
time_t timegm(struct tm * tm) __attribute__((__nonnull__(1)));
char * asctime(struct tm const * tm) __attribute__((__nonnull__(1)));
char * asctime_r(struct tm const * tm, char * buf) __attribute__((__nonnull__(1, 2)));
char * ctime(time_t const * timep) __attribute__((__nonnull__(1)));
char * ctime_r(time_t const * timep, char * buf) __attribute__((__nonnull__(1, 2)));
extern int getdate_err;
size_t strftime(char s[], size_t n, char const * f, struct tm const * tm) __attribute__((__nonnull__(1, 3, 4)));
__yasc_unimplemented("there is one locale: use strftime()") size_t strftime_l(char s[], size_t maxsize, char const * format, struct tm const * timeptr, locale_t locale) __attribute__((__nonnull__(3, 4)));
char * strptime(char const * s, char const * fmt, struct tm * tm) __attribute__((__nonnull__(1, 2, 3)));
__yasc_unimplemented("use strptime()") struct tm * getdate(char const * string) __attribute__((__nonnull__(1)));
#endif

#endif
