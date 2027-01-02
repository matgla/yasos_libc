// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module string.str (str.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STRING_STR_H
#define YASC_MODULE_STRING_STR_H
#include <sys/_attrs.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_attr
#ifdef __TINYC__
#define __yasc_attr(...) __attribute__((__VA_ARGS__))
#else
#define __yasc_attr(...)
#endif
#endif

#ifndef YASC_MODULE_STRING_STR_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import string.str
#else
typedef __SIZE_TYPE__ size_t;
size_t strlen(char const * s) __attribute__((__nonnull__(1)));
size_t strnlen(char const * s, size_t n) __attribute__((__nonnull__(1)));
char * strcpy(char * restrict dst, char const * src) __yasc_attr(__yasc_unsafe__("the destination has no size")) __attribute__((__nonnull__(1, 2)));
char * stpcpy(char * restrict dst, char const * src) __yasc_attr(__yasc_unsafe__("the destination has no size")) __attribute__((__nonnull__(1, 2)));
char * strncpy(char d[], char const * s, size_t n) __attribute__((__nonnull__(1, 2)));
char * stpncpy(char dst[], char const * src, size_t n) __attribute__((__nonnull__(1, 2)));
char * strcat(char * restrict dst, char const * src) __yasc_attr(__yasc_unsafe__("the destination has no size")) __attribute__((__nonnull__(1, 2)));
char * strncat(char * restrict d, char const * s, size_t n) __yasc_attr(__yasc_unsafe__("its bound is the source\'s, not the destination\'s")) __attribute__((__nonnull__(1, 2)));
size_t strlcpy(char dst[], char const * src, size_t size) __attribute__((__nonnull__(2)));
size_t strlcat(char dst[], char const * src, size_t size) __attribute__((__nonnull__(2)));
int strcmp(char const * str1, char const * str2) __attribute__((__nonnull__(1, 2)));
int strncmp(char const * str1, char const * str2, size_t n) __attribute__((__nonnull__(1, 2)));
char * strchr(char const * s, int c) __attribute__((__nonnull__(1)));
char * strrchr(char const * s, int c) __attribute__((__nonnull__(1)));
char * strpbrk(char const * s, char const * accept) __attribute__((__nonnull__(1, 2)));
char * strstr(char const * s, char const * r) __attribute__((__nonnull__(1, 2)));
size_t strspn(char const * str1, char const * str2) __attribute__((__nonnull__(1, 2)));
size_t strcspn(char const * str1, char const * str2) __attribute__((__nonnull__(1, 2)));
char * strtok(char * str, char const * delimiters) __attribute__((__nonnull__(2)));
char * strtok_r(char * str, char const * delimiters, char * * saveptr) __attribute__((__nonnull__(2, 3)));
#endif

#endif
