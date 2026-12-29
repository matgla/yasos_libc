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

/* C header of yasc module internal.syscall.system (system.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_INTERNAL_SYSCALL_SYSTEM_H
#define YASC_MODULE_INTERNAL_SYSCALL_SYSTEM_H
#include <private/internal/syscall/__core.h>

#ifdef __YASC__
#pragma yasc import internal.syscall.system
#else
struct sysinfo;
struct utsname;
#ifndef __yasc_def_internal_syscall_system_sysinfo_context
#define __yasc_def_internal_syscall_system_sysinfo_context
typedef struct sysinfo_context {
  struct sysinfo * info;
} sysinfo_context;
#endif
#ifndef __yasc_def_internal_syscall_system_uname_context
#define __yasc_def_internal_syscall_system_uname_context
typedef struct uname_context {
  struct utsname * buf;
} uname_context;
#endif
#ifndef __yasc_def_internal_syscall_system_sysconf_context
#define __yasc_def_internal_syscall_system_sysconf_context
typedef struct sysconf_context {
  int name;
  long * result;
} sysconf_context;
#endif
#ifndef __yasc_def_internal_syscall_system_getentropy_context
#define __yasc_def_internal_syscall_system_getentropy_context
typedef struct getentropy_context {
  void * buffer;
  size_t length;
} getentropy_context;
#endif
#ifndef __yasc_def_internal_syscall_system_reboot_context
#define __yasc_def_internal_syscall_system_reboot_context
typedef struct reboot_context {
  int cmd;
} reboot_context;
#endif
#endif

#endif
