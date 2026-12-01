// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// strtol, strtoul: Copyright (C) 2020 Marcel Rodrigues (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdlib.conv (conv.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_CONV_H
#define YASC_MODULE_STDLIB_CONV_H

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

#ifdef __YASC__
#pragma yasc import stdlib.conv
#else
int atoi(char const * s) __attribute__((__nonnull__(1)));
long atol(char const * s) __attribute__((__nonnull__(1)));
long long atoll(char const * s) __attribute__((__nonnull__(1)));
double atof(char const * s) __attribute__((__nonnull__(1)));
long strtol(char const * s, char * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
long __yasc_cg_strtol(char const * s, const char * * endptr, int base) __asm__("strtol");
#define strtol(s, endptr, base) _Generic((endptr), const char * *: __yasc_cg_strtol, default: strtol)(s, endptr, base)
#endif
long long strtoll(char const * s, char * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
long long __yasc_cg_strtoll(char const * s, const char * * endptr, int base) __asm__("strtoll");
#define strtoll(s, endptr, base) _Generic((endptr), const char * *: __yasc_cg_strtoll, default: strtoll)(s, endptr, base)
#endif
unsigned long strtoul(char const * s, char * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
unsigned long __yasc_cg_strtoul(char const * s, const char * * endptr, int base) __asm__("strtoul");
#define strtoul(s, endptr, base) _Generic((endptr), const char * *: __yasc_cg_strtoul, default: strtoul)(s, endptr, base)
#endif
unsigned long long strtoull(char const * s, char * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
unsigned long long __yasc_cg_strtoull(char const * s, const char * * endptr, int base) __asm__("strtoull");
#define strtoull(s, endptr, base) _Generic((endptr), const char * *: __yasc_cg_strtoull, default: strtoull)(s, endptr, base)
#endif
double strtod(char const * s, char * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
double __yasc_cg_strtod(char const * s, const char * * endptr) __asm__("strtod");
#define strtod(s, endptr) _Generic((endptr), const char * *: __yasc_cg_strtod, default: strtod)(s, endptr)
#endif
float strtof(char const * s, char * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
float __yasc_cg_strtof(char const * s, const char * * endptr) __asm__("strtof");
#define strtof(s, endptr) _Generic((endptr), const char * *: __yasc_cg_strtof, default: strtof)(s, endptr)
#endif
long double strtold(char const * s, char * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ >= 202311L && !defined(__cplusplus)
long double __yasc_cg_strtold(char const * s, const char * * endptr) __asm__("strtold");
#define strtold(s, endptr) _Generic((endptr), const char * *: __yasc_cg_strtold, default: strtold)(s, endptr)
#endif
__yasc_unimplemented("radix-64 conversions are not written yet") long a64l(char const * s) __attribute__((__nonnull__(1)));
__yasc_unimplemented("radix-64 conversions are not written yet") char * l64a(long value);
#endif

#endif
