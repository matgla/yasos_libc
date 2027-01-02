// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdlib.process (process.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_PROCESS_H
#define YASC_MODULE_STDLIB_PROCESS_H
#include <sys/wait.h>

#ifndef YASC_MODULE_STDLIB_PROCESS_BLOCKS

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr EXIT_SUCCESS
#pragma tcc yasc_constexpr EXIT_FAILURE
#endif
#endif

#ifdef __YASC__
#pragma yasc import stdlib.process
#else
__attribute__((__noreturn__)) void exit(int status);
__attribute__((__noreturn__)) void _Exit(int status);
__attribute__((__noreturn__)) void abort(void);
int atexit(void(* func) (void)) __attribute__((__nonnull__(1)));
__attribute__((__noreturn__)) void quick_exit(int status);
int at_quick_exit(void(* func) (void)) __attribute__((__nonnull__(1)));
int system(char const * cmd);
#endif

#endif
