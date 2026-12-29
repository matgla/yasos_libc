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

/* C header of yasc module internal.syscall.proc (proc.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_INTERNAL_SYSCALL_PROC_H
#define YASC_MODULE_INTERNAL_SYSCALL_PROC_H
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
#pragma yasc import internal.syscall.proc
#else
struct rlimit;
#ifndef __yasc_def_internal_syscall_proc_kill_context
#define __yasc_def_internal_syscall_proc_kill_context
typedef struct kill_context {
  pid_t pid;
  int sig;
} kill_context;
#endif
#ifndef __yasc_def_internal_syscall_proc_sigaction_context
#define __yasc_def_internal_syscall_proc_sigaction_context
typedef struct sigaction_context {
  int sig;
  int disposition;
  int * old;
} sigaction_context;
#endif
#ifndef __yasc_def_internal_syscall_proc_waitpid_context
#define __yasc_def_internal_syscall_proc_waitpid_context
typedef struct waitpid_context {
  pid_t pid;
  int * status;
  int options;
} waitpid_context;
#endif
#ifndef __yasc_def_internal_syscall_proc_execve_context
#define __yasc_def_internal_syscall_proc_execve_context
typedef struct execve_context {
  const char * filename;
  const char * const * const argv;
  const char * const * const envp;
} execve_context;
#endif
#ifndef __yasc_def_internal_syscall_proc_prlimit_context
#define __yasc_def_internal_syscall_proc_prlimit_context
typedef struct prlimit_context {
  pid_t pid;
  int resource;
  const struct rlimit * new_limit;
  struct rlimit * old_limit;
} prlimit_context;
#endif
#ifndef __yasc_def_internal_syscall_proc_setgid_context
#define __yasc_def_internal_syscall_proc_setgid_context
typedef struct setgid_context {
  gid_t gid;
} setgid_context;
#endif
#ifndef __yasc_def_internal_syscall_proc_getgroups_context
#define __yasc_def_internal_syscall_proc_getgroups_context
typedef struct getgroups_context {
  int size;
  gid_t * list;
} getgroups_context;
#endif
#ifndef __yasc_def_internal_syscall_proc_setgroups_context
#define __yasc_def_internal_syscall_proc_setgroups_context
typedef struct setgroups_context {
  size_t size;
  const gid_t * list;
} setgroups_context;
#endif
#ifndef __yasc_def_internal_syscall_proc_setuid_context
#define __yasc_def_internal_syscall_proc_setuid_context
typedef struct setuid_context {
  uid_t uid;
} setuid_context;
#endif
#ifndef __yasc_def_internal_syscall_proc_vfork_context
#define __yasc_def_internal_syscall_proc_vfork_context
typedef struct vfork_context {
  pid_t * pid __yasc_attr(__yasc_view__);
  void * lr;
  void * r9;
  void * sp;
  uint32_t is_fpu_used;
} vfork_context;
#endif
#ifndef __yasc_def_internal_syscall_proc_ptrace_context
#define __yasc_def_internal_syscall_proc_ptrace_context
typedef struct ptrace_context {
  int request;
  pid_t pid;
  void * addr;
  void * data;
} ptrace_context;
#endif
#endif

#endif
