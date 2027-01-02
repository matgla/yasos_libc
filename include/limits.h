// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Copyright (C) 2020 Marcel Rodrigues (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module limits (limits.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_LIMITS_H
#define YASC_MODULE_LIMITS_H

#ifndef YASC_MODULE_LIMITS_BLOCKS

#define CHAR_BIT 8
#define SCHAR_MIN (-127 - 1)
#define SCHAR_MAX 127
#define UCHAR_MAX 255
#if defined ( __CHAR_UNSIGNED__ )
#define CHAR_MIN 0
#define CHAR_MAX 255
#else
#define CHAR_MIN SCHAR_MIN
#define CHAR_MAX SCHAR_MAX
#endif
#define MB_LEN_MAX 4
#define SHRT_MIN (-32767 - 1)
#define SHRT_MAX 32767
#define USHRT_MAX 65535
#define INT_MIN (-2147483647 - 1)
#define INT_MAX 2147483647
#define UINT_MAX 4294967295u
#define PATH_MAX 128
#define CHARCLASS_NAME_MAX 14
#define RE_DUP_MAX 255
#define LLONG_MAX 9223372036854775807LL
#define LLONG_MIN (-9223372036854775807LL - 1)
#define ULLONG_MAX 0xffffffffffffffffULL
#if defined ( __x86_64__ ) || defined ( __aarch64__ )
#define LONG_MIN (-9223372036854775807l - 1)
#define LONG_MAX 9223372036854775807l
#define ULONG_MAX 18446744073709551615lu
#define SIZE_MAX 18446744073709551615lu
#else
#define LONG_MIN (-2147483647l - 1)
#define LONG_MAX 2147483647l
#define ULONG_MAX 4294967295ul
#define SIZE_MAX 0xffffffffu
#endif
#define LOGIN_NAME_MAX 32
#define _POSIX_NGROUPS_MAX 8
#define NGROUPS_MAX 32
#define NAME_MAX 255
#define PIPE_BUF 512
#define HOST_NAME_MAX 64
#define TTY_NAME_MAX 32
#define GETENTROPY_MAX 256
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr CHAR_BIT
#pragma tcc yasc_constexpr SCHAR_MIN
#pragma tcc yasc_constexpr SCHAR_MAX
#pragma tcc yasc_constexpr UCHAR_MAX
#pragma tcc yasc_constexpr CHAR_MIN
#pragma tcc yasc_constexpr CHAR_MAX
#pragma tcc yasc_constexpr MB_LEN_MAX
#pragma tcc yasc_constexpr SHRT_MIN
#pragma tcc yasc_constexpr SHRT_MAX
#pragma tcc yasc_constexpr USHRT_MAX
#pragma tcc yasc_constexpr INT_MIN
#pragma tcc yasc_constexpr INT_MAX
#pragma tcc yasc_constexpr UINT_MAX
#pragma tcc yasc_constexpr PATH_MAX
#pragma tcc yasc_constexpr CHARCLASS_NAME_MAX
#pragma tcc yasc_constexpr RE_DUP_MAX
#pragma tcc yasc_constexpr LLONG_MAX
#pragma tcc yasc_constexpr LLONG_MIN
#pragma tcc yasc_constexpr ULLONG_MAX
#pragma tcc yasc_constexpr LONG_MIN
#pragma tcc yasc_constexpr LONG_MAX
#pragma tcc yasc_constexpr ULONG_MAX
#pragma tcc yasc_constexpr SIZE_MAX
#pragma tcc yasc_constexpr LOGIN_NAME_MAX
#pragma tcc yasc_constexpr _POSIX_NGROUPS_MAX
#pragma tcc yasc_constexpr NGROUPS_MAX
#pragma tcc yasc_constexpr NAME_MAX
#pragma tcc yasc_constexpr PIPE_BUF
#pragma tcc yasc_constexpr HOST_NAME_MAX
#pragma tcc yasc_constexpr TTY_NAME_MAX
#pragma tcc yasc_constexpr GETENTROPY_MAX
#endif
#endif

#ifdef __YASC__
#pragma yasc import limits
#else
#endif

#endif
