// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module utime (utime.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_UTIME_H
#define YASC_MODULE_UTIME_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

#ifdef __YASC__
#pragma yasc import utime
#else
typedef long time_t;
#ifndef __yasc_def_utime_utimbuf
#define __yasc_def_utime_utimbuf
struct utimbuf {
  time_t actime;
  time_t modtime;
};
#endif
int utime(char const * path, struct utimbuf const * times) __attribute__((__nonnull__(1)));
#endif

#endif
