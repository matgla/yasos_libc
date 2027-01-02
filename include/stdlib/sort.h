// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// qsort is based on musl libc's qsort.c, Copyright (C) 2005-2011 Rich Felker
// (MIT licence)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdlib.sort (sort.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_SORT_H
#define YASC_MODULE_STDLIB_SORT_H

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

#ifndef YASC_MODULE_STDLIB_SORT_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import stdlib.sort
#else
typedef __SIZE_TYPE__ size_t;
void qsort(void * base, size_t nel, size_t width, int(* compar) (void const *, void const *)) __attribute__((__nonnull__(4)));
__yasc_unimplemented("qsort_r is not written yet") void qsort_r(void * base, size_t nel, size_t width, int(* compar) (void const *, void const *, void const *), void const * arg) __attribute__((__nonnull__(4)));
void * bsearch(void const * key, void const * base, size_t nmemb, size_t size, int(* compar) (void const *, void const *)) __attribute__((__nonnull__(1, 5)));
#endif

#endif
