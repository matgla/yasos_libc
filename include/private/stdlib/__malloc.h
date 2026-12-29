// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* Internal C header of yasc module stdlib.malloc (malloc.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_MALLOC_PRIVATE_H
#define YASC_MODULE_STDLIB_MALLOC_PRIVATE_H
#include <stdlib/malloc.h>
#include <stddef.h>

#ifdef __YASC__
#pragma yasc import stdlib.malloc
#else
extern int __malloc_map_flags;
void * memalign(size_t alignment, size_t size);
size_t malloc_usable_size(void const * ptr);
void __malloc_vfork_save(void);
void __malloc_vfork_restore(void);
void __malloc_stats(long out[], int n) __attribute__((__nonnull__(1)));
#endif

#endif
