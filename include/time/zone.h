// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module time.zone (zone.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_TIME_ZONE_H
#define YASC_MODULE_TIME_ZONE_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

#ifdef __YASC__
#pragma yasc import time.zone
#else
typedef long time_t;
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
char * asctime_r(struct tm const * tm, char * restrict buf) __attribute__((__nonnull__(1, 2)));
char * ctime(time_t const * timep) __attribute__((__nonnull__(1)));
char * ctime_r(time_t const * timep, char * buf) __attribute__((__nonnull__(1, 2)));
#endif

#endif
