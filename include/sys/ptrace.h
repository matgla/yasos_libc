/*
 Copyright (c) 2025 Mateusz Stadnik <matgla@live.com>

 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 SOFTWARE.
 */

/* C header of yasc module sys.ptrace (ptrace.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_PTRACE_H
#define YASC_MODULE_SYS_PTRACE_H
#include <sys/types.h>

#ifndef YASC_MODULE_SYS_PTRACE_BLOCKS

#define YASOS_PTRACE_BREAKPOINT 0xde01
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr YASOS_PTRACE_BREAKPOINT
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.ptrace
#else
#ifndef __yasc_def_sys_ptrace___ptrace_request
#define __yasc_def_sys_ptrace___ptrace_request
enum __ptrace_request {
  PTRACE_TRACEME = 0, PTRACE_PEEKTEXT = 1, PTRACE_PEEKDATA = 2, PTRACE_PEEKUSER = 3, PTRACE_POKETEXT = 4, PTRACE_POKEDATA = 5, PTRACE_POKEUSER = 6, PTRACE_CONT = 7, PTRACE_KILL = 8, PTRACE_SINGLESTEP = 9, PTRACE_GETREGS = 12, PTRACE_SETREGS = 13, PTRACE_ATTACH = 16, PTRACE_DETACH = 17, PTRACE_GETVFPREGS = 27, PTRACE_SETVFPREGS = 28, PTRACE_INTERRUPT = 16903,
};
#endif
#ifndef __yasc_def_sys_ptrace_user_regs
#define __yasc_def_sys_ptrace_user_regs
struct user_regs {
  unsigned long uregs[18];
};
#endif
#ifndef __yasc_def_sys_ptrace_user_vfp
#define __yasc_def_sys_ptrace_user_vfp
struct user_vfp {
  unsigned long long fpregs[32];
  unsigned long fpscr;
};
#endif
long ptrace(int request, ...);
#endif

#endif
