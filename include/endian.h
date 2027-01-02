// Copyright (c) 2025 Mateusz Stadnik <matgla@live.com>
// Please check the LICENSE file for copying conditions.

/* C header of yasc module endian (endian.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_ENDIAN_H
#define YASC_MODULE_ENDIAN_H

#ifndef YASC_MODULE_ENDIAN_BLOCKS

#define __LITTLE_ENDIAN 1234
#define __BIG_ENDIAN 4321
#define __PDP_ENDIAN 3412
#define __BYTE_ORDER __LITTLE_ENDIAN
#define LITTLE_ENDIAN __LITTLE_ENDIAN
#define BIG_ENDIAN __BIG_ENDIAN
#define PDP_ENDIAN __PDP_ENDIAN
#define BYTE_ORDER __BYTE_ORDER
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr __LITTLE_ENDIAN
#pragma tcc yasc_constexpr __BIG_ENDIAN
#pragma tcc yasc_constexpr __PDP_ENDIAN
#pragma tcc yasc_constexpr __BYTE_ORDER
#pragma tcc yasc_constexpr LITTLE_ENDIAN
#pragma tcc yasc_constexpr BIG_ENDIAN
#pragma tcc yasc_constexpr PDP_ENDIAN
#pragma tcc yasc_constexpr BYTE_ORDER
#endif
#endif

#ifdef __YASC__
#pragma yasc import endian
#else
#endif

#endif
