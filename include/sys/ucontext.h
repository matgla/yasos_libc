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

/* C header of yasc module sys.ucontext (ucontext.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_UCONTEXT_H
#define YASC_MODULE_SYS_UCONTEXT_H
#include <stddef.h>
#include <stdint.h>

#ifdef __YASC__
#pragma yasc import sys.ucontext
#else
#ifndef __yasc_def_sys_ucontext_sigset
#define __yasc_def_sys_ucontext_sigset
typedef struct sigset {
  unsigned long __bits[128 / sizeof(long)];
} sigset_t;
#endif
#ifndef __yasc_def_sys_ucontext_mcontext
#define __yasc_def_sys_ucontext_mcontext
typedef struct mcontext {
  uint32_t arm_pc;
  uint32_t arm_lr;
  uint32_t arm_fp;
} mcontext_t;
#endif
#ifndef __yasc_def_sys_ucontext_stack_t
#define __yasc_def_sys_ucontext_stack_t
typedef struct {
  void * ss_sp;
  int ss_flags;
  size_t ss_size;
} stack_t;
#endif
struct ucontext_t;
#ifndef __yasc_def_sys_ucontext_ucontext
#define __yasc_def_sys_ucontext_ucontext
typedef struct ucontext {
  struct ucontext_t * uc_link;
  sigset_t uc_sigmask;
  stack_t uc_stack;
  mcontext_t uc_mcontext;
} ucontext_t;
#endif
#endif

#endif
