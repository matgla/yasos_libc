// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// strtol, strtoul: Copyright (C) 2020 Marcel Rodrigues (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* Internal C header of yasc module stdlib.conv (conv.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_CONV_PRIVATE_H
#define YASC_MODULE_STDLIB_CONV_PRIVATE_H
#include <stdlib/conv.h>

#ifdef __YASC__
#pragma yasc import stdlib.conv
#else
char * itoa(int n, char * s, int base) __attribute__((__nonnull__(2)));
#endif

#endif
