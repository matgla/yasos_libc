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

/* C header of yasc module internal.syscall.dl (dl.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_INTERNAL_SYSCALL_DL_H
#define YASC_MODULE_INTERNAL_SYSCALL_DL_H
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
#pragma yasc import internal.syscall.dl
#else
#ifndef __yasc_def_internal_syscall_dl_dlopen_context
#define __yasc_def_internal_syscall_dl_dlopen_context
typedef struct dlopen_context {
  const char * path;
  int flags;
  void * * result;
} dlopen_context;
#endif
#ifndef __yasc_def_internal_syscall_dl_dlclose_context
#define __yasc_def_internal_syscall_dl_dlclose_context
typedef struct dlclose_context {
  void * handle;
} dlclose_context;
#endif
#ifndef __yasc_def_internal_syscall_dl_dlsym_context
#define __yasc_def_internal_syscall_dl_dlsym_context
typedef struct dlsym_context {
  const void * handle;
  const char * symbol __yasc_attr(__yasc_view__) __yasc_attr(__yasc_maybe__);
  void * * result __yasc_attr(__yasc_view__);
} dlsym_context;
#endif
#endif

#endif
