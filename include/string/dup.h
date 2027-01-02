// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// strdup: Copyright (C) 2019 Thorsten Glaser (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module string.dup (dup.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STRING_DUP_H
#define YASC_MODULE_STRING_DUP_H
#include <sys/_attrs.h>

#ifndef YASC_MODULE_STRING_DUP_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import string.dup
#else
typedef __SIZE_TYPE__ size_t;
char * strdup(char const * s) __attribute__((__malloc__)) __attribute__((__nonnull__(1)));
char * strndup(char const * s, size_t n) __attribute__((__malloc__)) __attribute__((__nonnull__(1)));
#endif

#endif
