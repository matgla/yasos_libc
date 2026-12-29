// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdlib.malloc (malloc.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_MALLOC_H
#define YASC_MODULE_STDLIB_MALLOC_H
#include <stddef.h>

#ifdef __YASC__
#pragma yasc import stdlib.malloc
#else
#define alloca(size) __builtin_alloca(size)
void free(void * ptr);
void * malloc(size_t size);
void * calloc(size_t n, size_t sz);
void * realloc(void * ptr, size_t size);
void * reallocarray(void * p, size_t n, size_t m);
int posix_memalign(void * * memptr, size_t alignment, size_t size);
void * aligned_alloc(size_t alignment, size_t size);
#endif

#endif
