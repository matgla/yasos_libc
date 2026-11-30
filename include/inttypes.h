// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module inttypes (inttypes.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_INTTYPES_H
#define YASC_MODULE_INTTYPES_H
#include <stdint.h>

#if __x86_64__ || __aarch64__
#define __PRI64 "l"
#define __PRIPTR "l"
#else
#define __PRI64 "ll"
#define __PRIPTR ""
#endif
#define PRId8 "d"
#define PRId16 "d"
#define PRId32 "d"
#define PRId64 __PRI64 "d"
#define PRIi8 "i"
#define PRIi16 "i"
#define PRIi32 "i"
#define PRIi64 __PRI64 "i"
#define PRIo8 "o"
#define PRIo16 "o"
#define PRIo32 "o"
#define PRIo64 __PRI64 "o"
#define PRIu8 "u"
#define PRIu16 "u"
#define PRIu32 "u"
#define PRIu64 __PRI64 "u"
#define PRIx8 "x"
#define PRIx16 "x"
#define PRIx32 "x"
#define PRIx64 __PRI64 "x"
#define PRIX8 "X"
#define PRIX16 "X"
#define PRIX32 "X"
#define PRIX64 __PRI64 "X"
#define PRIdLEAST8 PRId8
#define PRIdLEAST16 PRId16
#define PRIdLEAST32 PRId32
#define PRIdLEAST64 PRId64
#define PRIiLEAST8 PRIi8
#define PRIiLEAST16 PRIi16
#define PRIiLEAST32 PRIi32
#define PRIiLEAST64 PRIi64
#define PRIuLEAST8 PRIu8
#define PRIuLEAST16 PRIu16
#define PRIuLEAST32 PRIu32
#define PRIuLEAST64 PRIu64
#define PRIxLEAST8 PRIx8
#define PRIxLEAST16 PRIx16
#define PRIxLEAST32 PRIx32
#define PRIxLEAST64 PRIx64
#define PRIdFAST8 PRId8
#define PRIdFAST16 PRId16
#define PRIdFAST32 PRId32
#define PRIdFAST64 PRId64
#define PRIiFAST8 PRIi8
#define PRIiFAST16 PRIi16
#define PRIiFAST32 PRIi32
#define PRIiFAST64 PRIi64
#define PRIuFAST8 PRIu8
#define PRIuFAST16 PRIu16
#define PRIuFAST32 PRIu32
#define PRIuFAST64 PRIu64
#define PRIxFAST8 PRIx8
#define PRIxFAST16 PRIx16
#define PRIxFAST32 PRIx32
#define PRIxFAST64 PRIx64
#define PRIdMAX PRId64
#define PRIiMAX PRIi64
#define PRIoMAX PRIo64
#define PRIuMAX PRIu64
#define PRIxMAX PRIx64
#define PRIXMAX PRIX64
#define PRIdPTR __PRIPTR "d"
#define PRIiPTR __PRIPTR "i"
#define PRIoPTR __PRIPTR "o"
#define PRIuPTR __PRIPTR "u"
#define PRIxPTR __PRIPTR "x"
#define PRIXPTR __PRIPTR "X"
#define SCNd8 "hhd"
#define SCNd16 "hd"
#define SCNd32 "d"
#define SCNd64 __PRI64 "d"
#define SCNi8 "hhi"
#define SCNi16 "hi"
#define SCNi32 "i"
#define SCNi64 __PRI64 "i"
#define SCNo8 "hho"
#define SCNo16 "ho"
#define SCNo32 "o"
#define SCNo64 __PRI64 "o"
#define SCNu8 "hhu"
#define SCNu16 "hu"
#define SCNu32 "u"
#define SCNu64 __PRI64 "u"
#define SCNx8 "hhx"
#define SCNx16 "hx"
#define SCNx32 "x"
#define SCNx64 __PRI64 "x"
#define SCNdMAX SCNd64
#define SCNiMAX SCNi64
#define SCNuMAX SCNu64
#define SCNxMAX SCNx64
#define SCNdPTR __PRIPTR "d"
#define SCNiPTR __PRIPTR "i"
#define SCNuPTR __PRIPTR "u"
#define SCNxPTR __PRIPTR "x"
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr __PRI64
#pragma tcc yasc_constexpr __PRIPTR
#pragma tcc yasc_constexpr PRId8
#pragma tcc yasc_constexpr PRId16
#pragma tcc yasc_constexpr PRId32
#pragma tcc yasc_constexpr PRId64
#pragma tcc yasc_constexpr PRIi8
#pragma tcc yasc_constexpr PRIi16
#pragma tcc yasc_constexpr PRIi32
#pragma tcc yasc_constexpr PRIi64
#pragma tcc yasc_constexpr PRIo8
#pragma tcc yasc_constexpr PRIo16
#pragma tcc yasc_constexpr PRIo32
#pragma tcc yasc_constexpr PRIo64
#pragma tcc yasc_constexpr PRIu8
#pragma tcc yasc_constexpr PRIu16
#pragma tcc yasc_constexpr PRIu32
#pragma tcc yasc_constexpr PRIu64
#pragma tcc yasc_constexpr PRIx8
#pragma tcc yasc_constexpr PRIx16
#pragma tcc yasc_constexpr PRIx32
#pragma tcc yasc_constexpr PRIx64
#pragma tcc yasc_constexpr PRIX8
#pragma tcc yasc_constexpr PRIX16
#pragma tcc yasc_constexpr PRIX32
#pragma tcc yasc_constexpr PRIX64
#pragma tcc yasc_constexpr PRIdLEAST8
#pragma tcc yasc_constexpr PRIdLEAST16
#pragma tcc yasc_constexpr PRIdLEAST32
#pragma tcc yasc_constexpr PRIdLEAST64
#pragma tcc yasc_constexpr PRIiLEAST8
#pragma tcc yasc_constexpr PRIiLEAST16
#pragma tcc yasc_constexpr PRIiLEAST32
#pragma tcc yasc_constexpr PRIiLEAST64
#pragma tcc yasc_constexpr PRIuLEAST8
#pragma tcc yasc_constexpr PRIuLEAST16
#pragma tcc yasc_constexpr PRIuLEAST32
#pragma tcc yasc_constexpr PRIuLEAST64
#pragma tcc yasc_constexpr PRIxLEAST8
#pragma tcc yasc_constexpr PRIxLEAST16
#pragma tcc yasc_constexpr PRIxLEAST32
#pragma tcc yasc_constexpr PRIxLEAST64
#pragma tcc yasc_constexpr PRIdFAST8
#pragma tcc yasc_constexpr PRIdFAST16
#pragma tcc yasc_constexpr PRIdFAST32
#pragma tcc yasc_constexpr PRIdFAST64
#pragma tcc yasc_constexpr PRIiFAST8
#pragma tcc yasc_constexpr PRIiFAST16
#pragma tcc yasc_constexpr PRIiFAST32
#pragma tcc yasc_constexpr PRIiFAST64
#pragma tcc yasc_constexpr PRIuFAST8
#pragma tcc yasc_constexpr PRIuFAST16
#pragma tcc yasc_constexpr PRIuFAST32
#pragma tcc yasc_constexpr PRIuFAST64
#pragma tcc yasc_constexpr PRIxFAST8
#pragma tcc yasc_constexpr PRIxFAST16
#pragma tcc yasc_constexpr PRIxFAST32
#pragma tcc yasc_constexpr PRIxFAST64
#pragma tcc yasc_constexpr PRIdMAX
#pragma tcc yasc_constexpr PRIiMAX
#pragma tcc yasc_constexpr PRIoMAX
#pragma tcc yasc_constexpr PRIuMAX
#pragma tcc yasc_constexpr PRIxMAX
#pragma tcc yasc_constexpr PRIXMAX
#pragma tcc yasc_constexpr PRIdPTR
#pragma tcc yasc_constexpr PRIiPTR
#pragma tcc yasc_constexpr PRIoPTR
#pragma tcc yasc_constexpr PRIuPTR
#pragma tcc yasc_constexpr PRIxPTR
#pragma tcc yasc_constexpr PRIXPTR
#pragma tcc yasc_constexpr SCNd8
#pragma tcc yasc_constexpr SCNd16
#pragma tcc yasc_constexpr SCNd32
#pragma tcc yasc_constexpr SCNd64
#pragma tcc yasc_constexpr SCNi8
#pragma tcc yasc_constexpr SCNi16
#pragma tcc yasc_constexpr SCNi32
#pragma tcc yasc_constexpr SCNi64
#pragma tcc yasc_constexpr SCNo8
#pragma tcc yasc_constexpr SCNo16
#pragma tcc yasc_constexpr SCNo32
#pragma tcc yasc_constexpr SCNo64
#pragma tcc yasc_constexpr SCNu8
#pragma tcc yasc_constexpr SCNu16
#pragma tcc yasc_constexpr SCNu32
#pragma tcc yasc_constexpr SCNu64
#pragma tcc yasc_constexpr SCNx8
#pragma tcc yasc_constexpr SCNx16
#pragma tcc yasc_constexpr SCNx32
#pragma tcc yasc_constexpr SCNx64
#pragma tcc yasc_constexpr SCNdMAX
#pragma tcc yasc_constexpr SCNiMAX
#pragma tcc yasc_constexpr SCNuMAX
#pragma tcc yasc_constexpr SCNxMAX
#pragma tcc yasc_constexpr SCNdPTR
#pragma tcc yasc_constexpr SCNiPTR
#pragma tcc yasc_constexpr SCNuPTR
#pragma tcc yasc_constexpr SCNxPTR
#endif

#ifdef __YASC__
#pragma yasc import inttypes
#else
#endif

#endif
