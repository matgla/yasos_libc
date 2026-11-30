// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* string_safe: */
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

/* stringc: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// strdup: Copyright (C) 2019 Thorsten Glaser (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* strings: */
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

/* C header of yasc module string (string.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STRING_H
#define YASC_MODULE_STRING_H
#include <stddef.h>
#include <sys/_attrs.h>
#include <locale.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_attr
#ifdef __TINYC__
#define __yasc_attr(...) __attribute__((__VA_ARGS__))
#else
#define __yasc_attr(...)
#endif
#endif

#ifdef __YASC__
#pragma yasc import string
#else
size_t strlcpy(char dst[], char const * src, size_t size) __attribute__((__nonnull__(2)));
size_t strlcat(char dst[], char const * src, size_t size) __attribute__((__nonnull__(2)));
void * memset_explicit(void * s, int c, size_t n);
void explicit_bzero(void * s, size_t n);
char * strncpy(char d[], char const * s, long n) __attribute__((__nonnull__(1, 2)));
char * strcat(char * dst, char const * src) __yasc_attr(__yasc_unsafe__("the destination has no size")) __attribute__((__nonnull__(1, 2)));
char * strncat(char * d, const char * s, size_t n) __yasc_attr(__yasc_unsafe__("its bound is the source\'s, not the destination\'s"));
char * strstr(char const * s, char const * r) __attribute__((__nonnull__(1, 2)));
char * strdup(const char * s) __attribute__((__malloc__)) __attribute__((__nonnull__(1)));
int strcasecmp(char const * s1, char const * s2) __attribute__((__nonnull__(1, 2)));
int strncasecmp(char const * s1, char const * s2, size_t n) __attribute__((__nonnull__(1, 2)));
void * memccpy(void * dst, void const * src, int c, size_t n) __attribute__((__nonnull__(1, 2)));
void * memcpy(void * dst, void const * src, size_t n) __attribute__((__nonnull__(1, 2)));
void * mempcpy(void * dst, void const * src, size_t n) __attribute__((__nonnull__(1, 2)));
void * memmove(void * dst, void const * src, size_t n) __attribute__((__nonnull__(1, 2)));
void * memset(void * s, int v, size_t n) __attribute__((__nonnull__(1)));
void * memchr(void const * s, int c, long n);
void * memrchr(void const * s, int c, size_t n);
int memcmp(void const * s1, void const * s2, size_t n) __attribute__((__nonnull__(1, 2)));
char * strcpy(char * dst, char const * src) __yasc_attr(__yasc_unsafe__("the destination has no size")) __attribute__((__nonnull__(1, 2)));
char * strchr(char const * s, int c) __attribute__((__nonnull__(1)));
char * strrchr(char const * s, int c) __attribute__((__nonnull__(1)));
size_t strlen(const char * s) __attribute__((__nonnull__(1)));
size_t strnlen(const char * s, size_t n);
int strcmp(const char * str1, const char * str2) __attribute__((__nonnull__(1, 2)));
int strncmp(const char * str1, const char * str2, size_t n);
char * strndup(const char * s, size_t n) __attribute__((__malloc__));
size_t strspn(const char * s, const char * accept) __attribute__((__nonnull__(1, 2)));
size_t strcspn(const char * s, const char * reject) __attribute__((__nonnull__(1, 2)));
char * strtok(char * str, char const * delimiters) __attribute__((__nonnull__(2)));
char * strtok_r(char * str, char const * delimiters, char * * saveptr) __attribute__((__nonnull__(2, 3)));
void * __memchr_c(void const * s, int c, long n);
char * strerror(int errnum);
char * stpcpy(char * dst, char const * src) __yasc_attr(__yasc_unsafe__("the destination has no size")) __attribute__((__nonnull__(1, 2)));
char * stpncpy(char dst[], char const * src, size_t n) __attribute__((__nonnull__(1, 2)));
char * strpbrk(char const * s, char const * accept) __attribute__((__nonnull__(1, 2)));
#endif

#endif
