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

/* C header of yasc module sys.syscall.core (core.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_SYSCALL_CORE_H
#define YASC_MODULE_SYS_SYSCALL_CORE_H
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/_attrs.h>
#include <sys/syscall_ids.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_unimplemented
#if defined(__TINYC__) && defined(__has_attribute)
#if __has_attribute(__yasc_unimplemented__)
#define __yasc_unimplemented(why) __attribute__((__yasc_unimplemented__(why)))
#endif
#endif
#ifndef __yasc_unimplemented
#if defined(__GNUC__) || defined(__clang__) || defined(__TINYC__)
#define __yasc_unimplemented(why) __attribute__((__deprecated__("unimplemented: " why)))
#else
#define __yasc_unimplemented(why)
#endif
#endif
#endif

#define SYS_renameat2 sys_renameat2
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr SYS_renameat2
#endif

#ifdef __YASC__
#pragma yasc import sys.syscall.core
#else
typedef struct syscall_result {
  int err;
  int result;
} syscall_result;
typedef enum SystemCall {
  sys_start_root_process = 5, sys_stop_root_process, sys_create_process, sys_vfork, sys_semaphore_acquire, sys_semaphore_release, sys_getpid, sys_mkdir, sys_fstat, sys_isatty, sys_open, sys_close, sys_exit, sys_read, sys_kill, sys_write, sys_unlink, sys_link, sys_stat, sys_getentropy, sys_lseek, sys_wait, sys_times, sys_getdents, sys_ioctl, sys_gettimeofday, sys_waitpid, sys_execve, sys_nanosleep, sys_mmap, sys_munmap, sys_getcwd, sys_chdir, sys_time, sys_fcntl, sys_remove, sys_realpath, sys_mprotect, sys_dlopen, sys_dlclose, sys_dlsym, sys_renameat2, sys_geteuid, sys_getuid, sys_dup, sys_sysinfo, sys_sysconf, sys_access, sys_prlimit, sys_mremap, sys_klog_ctl, sys_ftruncate, sys_perf_dump, sys_pipe, sys_poll, sys_settimeofday, sys_utimensat, sys_readlink, sys_uname, sys_fchdir, sys_mount, sys_umount, sys_statvfs, sys_lseek64, sys_symlink, sys_chmod, sys_chown, sys_ptrace, sys_sigaction, sys_sync, sys_reboot, sys_getgid, sys_getegid, sys_setgid, sys_setegid, sys_getgroups, sys_setgroups, sys_setuid, sys_seteuid, SYSCALL_COUNT,
} SystemCall;
typedef char yasos_syscall_count_is_in_sync[(SYSCALL_COUNT == 84) ? 1 : - 1];
int trigger_syscall(int number, void const * args);
__yasc_unimplemented("syscall(2) is not written yet: call the function") long syscall(long number, ...);
#endif

#endif
