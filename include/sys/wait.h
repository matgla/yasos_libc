// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// wait() macros: Copyright (C) 2020 Thorsten Glaser (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module sys.wait (wait.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_WAIT_H
#define YASC_MODULE_SYS_WAIT_H
#include <sys/types.h>

#ifndef YASC_MODULE_SYS_WAIT_BLOCKS

#define WNOHANG 0x00000001
#define WUNTRACED 0x00000002
#define WSTOPPED 0x00000002
#define WEXITED 0x00000004
#define WCONTINUED 0x01000000
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr WNOHANG
#pragma tcc yasc_constexpr WUNTRACED
#pragma tcc yasc_constexpr WSTOPPED
#pragma tcc yasc_constexpr WEXITED
#pragma tcc yasc_constexpr WCONTINUED
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.wait
#else
pid_t waitpid(pid_t pid, int * status, int options);
pid_t wait(int * status);
#define WEXITSTATUS(s) (((s) & 0xff00) >> 8)
#define WTERMSIG(s) ((s) & 0x7f)
#define WSTOPSIG(s) (WEXITSTATUS((s)))
#define WCOREDUMP(s) ((s) & 0x80)
#define WIFEXITED(s) (WTERMSIG((s)) == 0)
#define WIFSTOPPED(s) (((s) & 0xff) == 0x7f)
#define WIFSIGNALED(s) (!WIFEXITED((s)) && !WIFSTOPPED((s)))
#define WIFCONTINUED(s) ((s) == 0xffff)
#endif

#endif
