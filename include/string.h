// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* locale: */
// Copyright (c) 2025 Mateusz Stadnik <matgla@live.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/* string.dup: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// strdup: Copyright (C) 2019 Thorsten Glaser (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* string.collate: */
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/* C header of yasc module string (string.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STRING_H
#define YASC_MODULE_STRING_H
#include <stddef.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_attr
#ifdef __TINYC__
#define __yasc_attr(...) __attribute__((__VA_ARGS__))
#else
#define __yasc_attr(...)
#endif
#endif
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

#ifndef YASC_MODULE_STRING_BLOCKS


#endif

#ifdef __YASC__
#pragma yasc import string
#else
typedef unsigned char locale_t;
typedef __SIZE_TYPE__ size_t;
void * memcpy(void * dst, void const * src, size_t n) __attribute__((__nonnull__(1, 2)));
void * mempcpy(void * dst, void const * src, size_t n) __attribute__((__nonnull__(1, 2)));
void * memmove(void * dst, void const * src, size_t n) __attribute__((__nonnull__(1, 2)));
void * memccpy(void * restrict dst, void const * src, int c, size_t n) __attribute__((__nonnull__(1, 2)));
void * memset(void * s, int v, size_t n) __attribute__((__nonnull__(1)));
void * memset_explicit(void * s, int c, size_t n);
void explicit_bzero(void * s, size_t n);
int memcmp(void const * s1, void const * s2, size_t n) __attribute__((__nonnull__(1, 2)));
void * memchr(void const * s, int c, size_t n);
void * memrchr(void const * s, int c, size_t n);
__yasc_unimplemented("substring search in memory is not written") void * memmem(void const * haystack, size_t haystacklen, void const * needle, size_t needlelen) __attribute__((__nonnull__(1, 3)));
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
char * strdup(char const * s) __attribute__((__malloc__)) __attribute__((__nonnull__(1)));
char * strndup(char const * s, size_t n) __attribute__((__malloc__)) __attribute__((__nonnull__(1)));
char * strerror(int errnum);
__yasc_unimplemented("only the C locale: use strerror") char * strerror_l(int errnum, locale_t locale);
__yasc_unimplemented("not written: use strerror") int strerror_r(int errnum, char buf[], size_t buflen) __attribute__((__nonnull__(2)));
__yasc_unimplemented("signal names are not written") char * strsignal(int signum);
__yasc_unimplemented("no collation: use strcmp") int strcoll(char const * s1, char const * s2) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("no collation: use strcmp") int strcoll_l(char const * s1, char const * s2, locale_t locale) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("no collation: copy the string") size_t strxfrm(char s1[], char const * s2, size_t n) __attribute__((__nonnull__(2)));
__yasc_unimplemented("no collation: copy the string") size_t strxfrm_l(char s1[], char const * s2, size_t n, locale_t locale) __attribute__((__nonnull__(2)));
#endif

#endif
