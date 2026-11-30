// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module linux.types (types.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_LINUX_TYPES_H
#define YASC_MODULE_LINUX_TYPES_H

#ifdef __YASC__
#pragma yasc import linux.types
#else
typedef unsigned int __u32;
typedef unsigned short __u16;
typedef unsigned char __u8;
#endif

#endif
