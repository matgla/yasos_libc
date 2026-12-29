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

/* C header of yasc module internal.syscall.mem (mem.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_INTERNAL_SYSCALL_MEM_H
#define YASC_MODULE_INTERNAL_SYSCALL_MEM_H
#include <private/internal/syscall/__core.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_attr
#ifdef __TINYC__
#define __yasc_attr(...) __attribute__((__VA_ARGS__))
#else
#define __yasc_attr(...)
#endif
#endif

#ifdef __YASC__
#pragma yasc import internal.syscall.mem
#else
#ifndef __yasc_def_internal_syscall_mem_munmap_context
#define __yasc_def_internal_syscall_mem_munmap_context
typedef struct munmap_context {
  void * addr;
  int length;
} munmap_context;
#endif
#ifndef __yasc_def_internal_syscall_mem_mremap_context
#define __yasc_def_internal_syscall_mem_mremap_context
typedef struct mremap_context {
  void * addr;
  int old_length;
  int new_length;
  int flags;
  void * * result __yasc_attr(__yasc_view__);
} mremap_context;
#endif
#ifndef __yasc_def_internal_syscall_mem_mprotect_context
#define __yasc_def_internal_syscall_mem_mprotect_context
typedef struct mprotect_context {
  void * addr;
  size_t length;
  int prot;
} mprotect_context;
#endif
#endif

#endif
