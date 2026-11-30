// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module time.format (format.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_TIME_FORMAT_H
#define YASC_MODULE_TIME_FORMAT_H
#include <time/zone.h>

#ifdef __YASC__
#pragma yasc import time.format
#else
long strftime(char s[], size_t n, char const * f, struct tm const * tm) __attribute__((__nonnull__(1, 3, 4)));
char * strptime(char const * s, char const * fmt, struct tm * tm) __attribute__((__nonnull__(1, 2, 3)));
#endif

#endif
