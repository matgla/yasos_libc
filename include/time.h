// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* syscalls: */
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

/* C header of yasc module time (time.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_TIME_H
#define YASC_MODULE_TIME_H
#include <sys/types.h>
#include <fcntl.h>
#include <sys/_time.h>
#include <sys/time.h>

#define CLOCKS_PER_SEC 1000000L
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr CLOCKS_PER_SEC
#endif

#ifdef __YASC__
#pragma yasc import time
#else
time_t time(time_t * timep);
int nanosleep(struct timespec const * req, struct timespec * rem) __attribute__((__nonnull__(1)));
typedef long clock_t;
clock_t clock(void);
int clock_gettime(clockid_t clockid, struct timespec * res) __attribute__((__nonnull__(2)));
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
long strftime(char s[], size_t n, char const * f, struct tm const * tm) __attribute__((__nonnull__(1, 3, 4)));
char * strptime(char const * s, char const * fmt, struct tm * tm) __attribute__((__nonnull__(1, 2, 3)));
#endif

#endif
