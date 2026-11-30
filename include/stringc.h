// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// strdup: Copyright (C) 2019 Thorsten Glaser (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stringc (stringc.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STRINGC_H
#define YASC_MODULE_STRINGC_H
#include <stddef.h>
#include <sys/_attrs.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_attr
#ifdef __TINYC__
#define __yasc_attr(...) __attribute__((__VA_ARGS__))
#else
#define __yasc_attr(...)
#endif
#endif

#ifdef __YASC__
#pragma yasc import stringc
#else
char * strncpy(char d[], char const * s, long n) __attribute__((__nonnull__(1, 2)));
char * strcat(char * dst, char const * src) __yasc_attr(__yasc_unsafe__("the destination has no size")) __attribute__((__nonnull__(1, 2)));
char * strncat(char * d, const char * s, size_t n) __yasc_attr(__yasc_unsafe__("its bound is the source\'s, not the destination\'s"));
char * strstr(char const * s, char const * r) __attribute__((__nonnull__(1, 2)));
char * strdup(const char * s) __attribute__((__malloc__)) __attribute__((__nonnull__(1)));
#endif

#endif
