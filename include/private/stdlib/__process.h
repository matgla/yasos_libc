// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* Internal C header of yasc module stdlib.process (process.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_PROCESS_PRIVATE_H
#define YASC_MODULE_STDLIB_PROCESS_PRIVATE_H
#include <stdlib/process.h>

#ifdef __YASC__
#pragma yasc import stdlib.process
#else
int on_exit(void(* func) (int, void const *), void const * arg) __attribute__((__nonnull__(1, 2)));
__attribute__((__noreturn__)) void __libc_finalize_and_exit(int status);
extern void * __yasos_fini_table;
extern void * __yasos_fini_got;
#endif

#endif
