// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module inttypes (inttypes.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_INTTYPES_H
#define YASC_MODULE_INTTYPES_H
#include <stdint.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_unimplemented
#if defined(__TINYC__) && defined(__has_attribute)
#if __has_attribute(__yasc_unimplemented__)
#define __yasc_unimplemented(why) __attribute__((__yasc_unimplemented__(why)))
#endif
#endif
#ifndef __yasc_unimplemented
#if defined(__GNUC__) || defined(__clang__) || defined(__TINYC__)
#define __yasc_unimplemented(why) __attribute__((__deprecated__("unimplemented: " why)))
#else
#define __yasc_unimplemented(why)
#endif
#endif
#endif

#ifndef YASC_MODULE_INTTYPES_BLOCKS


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
#define PRIdLEAST8 PRId8
#define PRIdLEAST16 PRId16
#define PRIdLEAST32 PRId32
#define PRIdLEAST64 PRId64
#define PRIdFAST8 PRId8
#define PRIdFAST16 PRId16
#define PRIdFAST32 PRId32
#define PRIdFAST64 PRId64
#define PRIdMAX PRId64
#define PRIdPTR __PRIPTR "d"
#define PRIi8 "i"
#define PRIi16 "i"
#define PRIi32 "i"
#define PRIi64 __PRI64 "i"
#define PRIiLEAST8 PRIi8
#define PRIiLEAST16 PRIi16
#define PRIiLEAST32 PRIi32
#define PRIiLEAST64 PRIi64
#define PRIiFAST8 PRIi8
#define PRIiFAST16 PRIi16
#define PRIiFAST32 PRIi32
#define PRIiFAST64 PRIi64
#define PRIiMAX PRIi64
#define PRIiPTR __PRIPTR "i"
#define PRIo8 "o"
#define PRIo16 "o"
#define PRIo32 "o"
#define PRIo64 __PRI64 "o"
#define PRIoLEAST8 PRIo8
#define PRIoLEAST16 PRIo16
#define PRIoLEAST32 PRIo32
#define PRIoLEAST64 PRIo64
#define PRIoFAST8 PRIo8
#define PRIoFAST16 PRIo16
#define PRIoFAST32 PRIo32
#define PRIoFAST64 PRIo64
#define PRIoMAX PRIo64
#define PRIoPTR __PRIPTR "o"
#define PRIu8 "u"
#define PRIu16 "u"
#define PRIu32 "u"
#define PRIu64 __PRI64 "u"
#define PRIuLEAST8 PRIu8
#define PRIuLEAST16 PRIu16
#define PRIuLEAST32 PRIu32
#define PRIuLEAST64 PRIu64
#define PRIuFAST8 PRIu8
#define PRIuFAST16 PRIu16
#define PRIuFAST32 PRIu32
#define PRIuFAST64 PRIu64
#define PRIuMAX PRIu64
#define PRIuPTR __PRIPTR "u"
#define PRIx8 "x"
#define PRIx16 "x"
#define PRIx32 "x"
#define PRIx64 __PRI64 "x"
#define PRIxLEAST8 PRIx8
#define PRIxLEAST16 PRIx16
#define PRIxLEAST32 PRIx32
#define PRIxLEAST64 PRIx64
#define PRIxFAST8 PRIx8
#define PRIxFAST16 PRIx16
#define PRIxFAST32 PRIx32
#define PRIxFAST64 PRIx64
#define PRIxMAX PRIx64
#define PRIxPTR __PRIPTR "x"
#define PRIX8 "X"
#define PRIX16 "X"
#define PRIX32 "X"
#define PRIX64 __PRI64 "X"
#define PRIXLEAST8 PRIX8
#define PRIXLEAST16 PRIX16
#define PRIXLEAST32 PRIX32
#define PRIXLEAST64 PRIX64
#define PRIXFAST8 PRIX8
#define PRIXFAST16 PRIX16
#define PRIXFAST32 PRIX32
#define PRIXFAST64 PRIX64
#define PRIXMAX PRIX64
#define PRIXPTR __PRIPTR "X"
#define PRIb8 "b"
#define PRIb16 "b"
#define PRIb32 "b"
#define PRIb64 __PRI64 "b"
#define PRIbLEAST8 PRIb8
#define PRIbLEAST16 PRIb16
#define PRIbLEAST32 PRIb32
#define PRIbLEAST64 PRIb64
#define PRIbFAST8 PRIb8
#define PRIbFAST16 PRIb16
#define PRIbFAST32 PRIb32
#define PRIbFAST64 PRIb64
#define PRIbMAX PRIb64
#define PRIbPTR __PRIPTR "b"
#define PRIB8 "B"
#define PRIB16 "B"
#define PRIB32 "B"
#define PRIB64 __PRI64 "B"
#define PRIBLEAST8 PRIB8
#define PRIBLEAST16 PRIB16
#define PRIBLEAST32 PRIB32
#define PRIBLEAST64 PRIB64
#define PRIBFAST8 PRIB8
#define PRIBFAST16 PRIB16
#define PRIBFAST32 PRIB32
#define PRIBFAST64 PRIB64
#define PRIBMAX PRIB64
#define PRIBPTR __PRIPTR "B"
#define SCNd8 "hhd"
#define SCNd16 "hd"
#define SCNd32 "d"
#define SCNd64 __PRI64 "d"
#define SCNdLEAST8 SCNd8
#define SCNdLEAST16 SCNd16
#define SCNdLEAST32 SCNd32
#define SCNdLEAST64 SCNd64
#define SCNdFAST8 SCNd8
#define SCNdFAST16 SCNd16
#define SCNdFAST32 SCNd32
#define SCNdFAST64 SCNd64
#define SCNdMAX SCNd64
#define SCNdPTR __PRIPTR "d"
#define SCNi8 "hhi"
#define SCNi16 "hi"
#define SCNi32 "i"
#define SCNi64 __PRI64 "i"
#define SCNiLEAST8 SCNi8
#define SCNiLEAST16 SCNi16
#define SCNiLEAST32 SCNi32
#define SCNiLEAST64 SCNi64
#define SCNiFAST8 SCNi8
#define SCNiFAST16 SCNi16
#define SCNiFAST32 SCNi32
#define SCNiFAST64 SCNi64
#define SCNiMAX SCNi64
#define SCNiPTR __PRIPTR "i"
#define SCNo8 "hho"
#define SCNo16 "ho"
#define SCNo32 "o"
#define SCNo64 __PRI64 "o"
#define SCNoLEAST8 SCNo8
#define SCNoLEAST16 SCNo16
#define SCNoLEAST32 SCNo32
#define SCNoLEAST64 SCNo64
#define SCNoFAST8 SCNo8
#define SCNoFAST16 SCNo16
#define SCNoFAST32 SCNo32
#define SCNoFAST64 SCNo64
#define SCNoMAX SCNo64
#define SCNoPTR __PRIPTR "o"
#define SCNu8 "hhu"
#define SCNu16 "hu"
#define SCNu32 "u"
#define SCNu64 __PRI64 "u"
#define SCNuLEAST8 SCNu8
#define SCNuLEAST16 SCNu16
#define SCNuLEAST32 SCNu32
#define SCNuLEAST64 SCNu64
#define SCNuFAST8 SCNu8
#define SCNuFAST16 SCNu16
#define SCNuFAST32 SCNu32
#define SCNuFAST64 SCNu64
#define SCNuMAX SCNu64
#define SCNuPTR __PRIPTR "u"
#define SCNx8 "hhx"
#define SCNx16 "hx"
#define SCNx32 "x"
#define SCNx64 __PRI64 "x"
#define SCNxLEAST8 SCNx8
#define SCNxLEAST16 SCNx16
#define SCNxLEAST32 SCNx32
#define SCNxLEAST64 SCNx64
#define SCNxFAST8 SCNx8
#define SCNxFAST16 SCNx16
#define SCNxFAST32 SCNx32
#define SCNxFAST64 SCNx64
#define SCNxMAX SCNx64
#define SCNxPTR __PRIPTR "x"
#define SCNb8 "hhb"
#define SCNb16 "hb"
#define SCNb32 "b"
#define SCNb64 __PRI64 "b"
#define SCNbLEAST8 SCNb8
#define SCNbLEAST16 SCNb16
#define SCNbLEAST32 SCNb32
#define SCNbLEAST64 SCNb64
#define SCNbFAST8 SCNb8
#define SCNbFAST16 SCNb16
#define SCNbFAST32 SCNb32
#define SCNbFAST64 SCNb64
#define SCNbMAX SCNb64
#define SCNbPTR __PRIPTR "b"
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr __PRI64
#pragma tcc yasc_constexpr __PRIPTR
#pragma tcc yasc_constexpr PRId8
#pragma tcc yasc_constexpr PRId16
#pragma tcc yasc_constexpr PRId32
#pragma tcc yasc_constexpr PRId64
#pragma tcc yasc_constexpr PRIdLEAST8
#pragma tcc yasc_constexpr PRIdLEAST16
#pragma tcc yasc_constexpr PRIdLEAST32
#pragma tcc yasc_constexpr PRIdLEAST64
#pragma tcc yasc_constexpr PRIdFAST8
#pragma tcc yasc_constexpr PRIdFAST16
#pragma tcc yasc_constexpr PRIdFAST32
#pragma tcc yasc_constexpr PRIdFAST64
#pragma tcc yasc_constexpr PRIdMAX
#pragma tcc yasc_constexpr PRIdPTR
#pragma tcc yasc_constexpr PRIi8
#pragma tcc yasc_constexpr PRIi16
#pragma tcc yasc_constexpr PRIi32
#pragma tcc yasc_constexpr PRIi64
#pragma tcc yasc_constexpr PRIiLEAST8
#pragma tcc yasc_constexpr PRIiLEAST16
#pragma tcc yasc_constexpr PRIiLEAST32
#pragma tcc yasc_constexpr PRIiLEAST64
#pragma tcc yasc_constexpr PRIiFAST8
#pragma tcc yasc_constexpr PRIiFAST16
#pragma tcc yasc_constexpr PRIiFAST32
#pragma tcc yasc_constexpr PRIiFAST64
#pragma tcc yasc_constexpr PRIiMAX
#pragma tcc yasc_constexpr PRIiPTR
#pragma tcc yasc_constexpr PRIo8
#pragma tcc yasc_constexpr PRIo16
#pragma tcc yasc_constexpr PRIo32
#pragma tcc yasc_constexpr PRIo64
#pragma tcc yasc_constexpr PRIoLEAST8
#pragma tcc yasc_constexpr PRIoLEAST16
#pragma tcc yasc_constexpr PRIoLEAST32
#pragma tcc yasc_constexpr PRIoLEAST64
#pragma tcc yasc_constexpr PRIoFAST8
#pragma tcc yasc_constexpr PRIoFAST16
#pragma tcc yasc_constexpr PRIoFAST32
#pragma tcc yasc_constexpr PRIoFAST64
#pragma tcc yasc_constexpr PRIoMAX
#pragma tcc yasc_constexpr PRIoPTR
#pragma tcc yasc_constexpr PRIu8
#pragma tcc yasc_constexpr PRIu16
#pragma tcc yasc_constexpr PRIu32
#pragma tcc yasc_constexpr PRIu64
#pragma tcc yasc_constexpr PRIuLEAST8
#pragma tcc yasc_constexpr PRIuLEAST16
#pragma tcc yasc_constexpr PRIuLEAST32
#pragma tcc yasc_constexpr PRIuLEAST64
#pragma tcc yasc_constexpr PRIuFAST8
#pragma tcc yasc_constexpr PRIuFAST16
#pragma tcc yasc_constexpr PRIuFAST32
#pragma tcc yasc_constexpr PRIuFAST64
#pragma tcc yasc_constexpr PRIuMAX
#pragma tcc yasc_constexpr PRIuPTR
#pragma tcc yasc_constexpr PRIx8
#pragma tcc yasc_constexpr PRIx16
#pragma tcc yasc_constexpr PRIx32
#pragma tcc yasc_constexpr PRIx64
#pragma tcc yasc_constexpr PRIxLEAST8
#pragma tcc yasc_constexpr PRIxLEAST16
#pragma tcc yasc_constexpr PRIxLEAST32
#pragma tcc yasc_constexpr PRIxLEAST64
#pragma tcc yasc_constexpr PRIxFAST8
#pragma tcc yasc_constexpr PRIxFAST16
#pragma tcc yasc_constexpr PRIxFAST32
#pragma tcc yasc_constexpr PRIxFAST64
#pragma tcc yasc_constexpr PRIxMAX
#pragma tcc yasc_constexpr PRIxPTR
#pragma tcc yasc_constexpr PRIX8
#pragma tcc yasc_constexpr PRIX16
#pragma tcc yasc_constexpr PRIX32
#pragma tcc yasc_constexpr PRIX64
#pragma tcc yasc_constexpr PRIXLEAST8
#pragma tcc yasc_constexpr PRIXLEAST16
#pragma tcc yasc_constexpr PRIXLEAST32
#pragma tcc yasc_constexpr PRIXLEAST64
#pragma tcc yasc_constexpr PRIXFAST8
#pragma tcc yasc_constexpr PRIXFAST16
#pragma tcc yasc_constexpr PRIXFAST32
#pragma tcc yasc_constexpr PRIXFAST64
#pragma tcc yasc_constexpr PRIXMAX
#pragma tcc yasc_constexpr PRIXPTR
#pragma tcc yasc_constexpr PRIb8
#pragma tcc yasc_constexpr PRIb16
#pragma tcc yasc_constexpr PRIb32
#pragma tcc yasc_constexpr PRIb64
#pragma tcc yasc_constexpr PRIbLEAST8
#pragma tcc yasc_constexpr PRIbLEAST16
#pragma tcc yasc_constexpr PRIbLEAST32
#pragma tcc yasc_constexpr PRIbLEAST64
#pragma tcc yasc_constexpr PRIbFAST8
#pragma tcc yasc_constexpr PRIbFAST16
#pragma tcc yasc_constexpr PRIbFAST32
#pragma tcc yasc_constexpr PRIbFAST64
#pragma tcc yasc_constexpr PRIbMAX
#pragma tcc yasc_constexpr PRIbPTR
#pragma tcc yasc_constexpr PRIB8
#pragma tcc yasc_constexpr PRIB16
#pragma tcc yasc_constexpr PRIB32
#pragma tcc yasc_constexpr PRIB64
#pragma tcc yasc_constexpr PRIBLEAST8
#pragma tcc yasc_constexpr PRIBLEAST16
#pragma tcc yasc_constexpr PRIBLEAST32
#pragma tcc yasc_constexpr PRIBLEAST64
#pragma tcc yasc_constexpr PRIBFAST8
#pragma tcc yasc_constexpr PRIBFAST16
#pragma tcc yasc_constexpr PRIBFAST32
#pragma tcc yasc_constexpr PRIBFAST64
#pragma tcc yasc_constexpr PRIBMAX
#pragma tcc yasc_constexpr PRIBPTR
#pragma tcc yasc_constexpr SCNd8
#pragma tcc yasc_constexpr SCNd16
#pragma tcc yasc_constexpr SCNd32
#pragma tcc yasc_constexpr SCNd64
#pragma tcc yasc_constexpr SCNdLEAST8
#pragma tcc yasc_constexpr SCNdLEAST16
#pragma tcc yasc_constexpr SCNdLEAST32
#pragma tcc yasc_constexpr SCNdLEAST64
#pragma tcc yasc_constexpr SCNdFAST8
#pragma tcc yasc_constexpr SCNdFAST16
#pragma tcc yasc_constexpr SCNdFAST32
#pragma tcc yasc_constexpr SCNdFAST64
#pragma tcc yasc_constexpr SCNdMAX
#pragma tcc yasc_constexpr SCNdPTR
#pragma tcc yasc_constexpr SCNi8
#pragma tcc yasc_constexpr SCNi16
#pragma tcc yasc_constexpr SCNi32
#pragma tcc yasc_constexpr SCNi64
#pragma tcc yasc_constexpr SCNiLEAST8
#pragma tcc yasc_constexpr SCNiLEAST16
#pragma tcc yasc_constexpr SCNiLEAST32
#pragma tcc yasc_constexpr SCNiLEAST64
#pragma tcc yasc_constexpr SCNiFAST8
#pragma tcc yasc_constexpr SCNiFAST16
#pragma tcc yasc_constexpr SCNiFAST32
#pragma tcc yasc_constexpr SCNiFAST64
#pragma tcc yasc_constexpr SCNiMAX
#pragma tcc yasc_constexpr SCNiPTR
#pragma tcc yasc_constexpr SCNo8
#pragma tcc yasc_constexpr SCNo16
#pragma tcc yasc_constexpr SCNo32
#pragma tcc yasc_constexpr SCNo64
#pragma tcc yasc_constexpr SCNoLEAST8
#pragma tcc yasc_constexpr SCNoLEAST16
#pragma tcc yasc_constexpr SCNoLEAST32
#pragma tcc yasc_constexpr SCNoLEAST64
#pragma tcc yasc_constexpr SCNoFAST8
#pragma tcc yasc_constexpr SCNoFAST16
#pragma tcc yasc_constexpr SCNoFAST32
#pragma tcc yasc_constexpr SCNoFAST64
#pragma tcc yasc_constexpr SCNoMAX
#pragma tcc yasc_constexpr SCNoPTR
#pragma tcc yasc_constexpr SCNu8
#pragma tcc yasc_constexpr SCNu16
#pragma tcc yasc_constexpr SCNu32
#pragma tcc yasc_constexpr SCNu64
#pragma tcc yasc_constexpr SCNuLEAST8
#pragma tcc yasc_constexpr SCNuLEAST16
#pragma tcc yasc_constexpr SCNuLEAST32
#pragma tcc yasc_constexpr SCNuLEAST64
#pragma tcc yasc_constexpr SCNuFAST8
#pragma tcc yasc_constexpr SCNuFAST16
#pragma tcc yasc_constexpr SCNuFAST32
#pragma tcc yasc_constexpr SCNuFAST64
#pragma tcc yasc_constexpr SCNuMAX
#pragma tcc yasc_constexpr SCNuPTR
#pragma tcc yasc_constexpr SCNx8
#pragma tcc yasc_constexpr SCNx16
#pragma tcc yasc_constexpr SCNx32
#pragma tcc yasc_constexpr SCNx64
#pragma tcc yasc_constexpr SCNxLEAST8
#pragma tcc yasc_constexpr SCNxLEAST16
#pragma tcc yasc_constexpr SCNxLEAST32
#pragma tcc yasc_constexpr SCNxLEAST64
#pragma tcc yasc_constexpr SCNxFAST8
#pragma tcc yasc_constexpr SCNxFAST16
#pragma tcc yasc_constexpr SCNxFAST32
#pragma tcc yasc_constexpr SCNxFAST64
#pragma tcc yasc_constexpr SCNxMAX
#pragma tcc yasc_constexpr SCNxPTR
#pragma tcc yasc_constexpr SCNb8
#pragma tcc yasc_constexpr SCNb16
#pragma tcc yasc_constexpr SCNb32
#pragma tcc yasc_constexpr SCNb64
#pragma tcc yasc_constexpr SCNbLEAST8
#pragma tcc yasc_constexpr SCNbLEAST16
#pragma tcc yasc_constexpr SCNbLEAST32
#pragma tcc yasc_constexpr SCNbLEAST64
#pragma tcc yasc_constexpr SCNbFAST8
#pragma tcc yasc_constexpr SCNbFAST16
#pragma tcc yasc_constexpr SCNbFAST32
#pragma tcc yasc_constexpr SCNbFAST64
#pragma tcc yasc_constexpr SCNbMAX
#pragma tcc yasc_constexpr SCNbPTR
#endif
#endif

#ifdef __YASC__
#pragma yasc import inttypes
#else
typedef __WCHAR_TYPE__ wchar_t;
#ifndef __yasc_def_inttypes_imaxdiv_t
#define __yasc_def_inttypes_imaxdiv_t
typedef struct {
  intmax_t quot;
  intmax_t rem;
} imaxdiv_t;
#endif
__yasc_unimplemented("imaxabs is not written yet: use llabs") intmax_t imaxabs(intmax_t j);
__yasc_unimplemented("imaxdiv is not written yet: use lldiv") imaxdiv_t imaxdiv(intmax_t numer, intmax_t denom);
__yasc_unimplemented("strtoimax is not written yet: use strtoll") intmax_t strtoimax(char const * nptr, char * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
__yasc_unimplemented("strtoimax is not written yet: use strtoll") intmax_t __yasc_cg_strtoimax(char const * nptr, const char * * endptr, int base) __asm__("strtoimax");
#define strtoimax(nptr, endptr, base) _Generic((endptr), const char * *: __yasc_cg_strtoimax, default: strtoimax)(nptr, endptr, base)
#endif
__yasc_unimplemented("strtoumax is not written yet: use strtoull") uintmax_t strtoumax(char const * nptr, char * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
__yasc_unimplemented("strtoumax is not written yet: use strtoull") uintmax_t __yasc_cg_strtoumax(char const * nptr, const char * * endptr, int base) __asm__("strtoumax");
#define strtoumax(nptr, endptr, base) _Generic((endptr), const char * *: __yasc_cg_strtoumax, default: strtoumax)(nptr, endptr, base)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") intmax_t wcstoimax(wchar_t const * nptr, wchar_t * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") intmax_t __yasc_cg_wcstoimax(wchar_t const * nptr, const wchar_t * * endptr, int base) __asm__("wcstoimax");
#define wcstoimax(nptr, endptr, base) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstoimax, default: wcstoimax)(nptr, endptr, base)
#endif
__yasc_unimplemented("wide-string conversions are not written yet") uintmax_t wcstoumax(wchar_t const * nptr, wchar_t * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
__yasc_unimplemented("wide-string conversions are not written yet") uintmax_t __yasc_cg_wcstoumax(wchar_t const * nptr, const wchar_t * * endptr, int base) __asm__("wcstoumax");
#define wcstoumax(nptr, endptr, base) _Generic((endptr), const wchar_t * *: __yasc_cg_wcstoumax, default: wcstoumax)(nptr, endptr, base)
#endif
#endif

#endif
