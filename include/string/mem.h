// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module string.mem (mem.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STRING_MEM_H
#define YASC_MODULE_STRING_MEM_H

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

#ifndef YASC_MODULE_STRING_MEM_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import string.mem
#else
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
#endif

#endif
