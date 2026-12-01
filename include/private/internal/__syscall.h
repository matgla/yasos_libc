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

/* sys.perf: */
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

/* C header of yasc module internal.syscall (syscall.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_INTERNAL_SYSCALL_H
#define YASC_MODULE_INTERNAL_SYSCALL_H
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/_attrs.h>
#include <stdbool.h>
#include <private/internal/__syscall_ids.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_attr
#ifdef __TINYC__
#define __yasc_attr(...) __attribute__((__VA_ARGS__))
#else
#define __yasc_attr(...)
#endif
#endif


#define RENAME_NOREPLACE (1 << 0)
#define RENAME_EXCHANGE (1 << 1)
#define RENAME_WHITEOUT (1 << 2)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr RENAME_NOREPLACE
#pragma tcc yasc_constexpr RENAME_EXCHANGE
#pragma tcc yasc_constexpr RENAME_WHITEOUT
#endif

#ifdef __YASC__
#pragma yasc import internal.syscall
#else
#ifndef __yasc_def_internal_syscall_core_syscall_result
#define __yasc_def_internal_syscall_core_syscall_result
typedef struct syscall_result {
  int err;
  int result;
} syscall_result;
#endif
#ifndef __yasc_def_internal_syscall_core_SystemCall
#define __yasc_def_internal_syscall_core_SystemCall
typedef enum SystemCall {
  sys_start_root_process = 5, sys_stop_root_process, sys_create_process, sys_vfork, sys_semaphore_acquire, sys_semaphore_release, sys_getpid, sys_mkdir, sys_fstat, sys_isatty, sys_open, sys_close, sys_exit, sys_read, sys_kill, sys_write, sys_unlink, sys_link, sys_stat, sys_getentropy, sys_lseek, sys_wait, sys_times, sys_getdents, sys_ioctl, sys_gettimeofday, sys_waitpid, sys_execve, sys_nanosleep, sys_mmap, sys_munmap, sys_getcwd, sys_chdir, sys_time, sys_fcntl, sys_remove, sys_realpath, sys_mprotect, sys_dlopen, sys_dlclose, sys_dlsym, sys_renameat2, sys_geteuid, sys_getuid, sys_dup, sys_sysinfo, sys_sysconf, sys_access, sys_prlimit, sys_mremap, sys_klog_ctl, sys_ftruncate, sys_perf_dump, sys_pipe, sys_poll, sys_settimeofday, sys_utimensat, sys_readlink, sys_uname, sys_fchdir, sys_mount, sys_umount, sys_statvfs, sys_lseek64, sys_symlink, sys_chmod, sys_chown, sys_ptrace, sys_sigaction, sys_sync, sys_reboot, sys_getgid, sys_getegid, sys_setgid, sys_setegid, sys_getgroups, sys_setgroups, sys_setuid, sys_seteuid, SYSCALL_COUNT,
} SystemCall;
#endif
typedef char yasos_syscall_count_is_in_sync[(SYSCALL_COUNT == 84) ? 1 : - 1];
int trigger_syscall(int number, void const * args);
#ifndef __yasc_def_poll_pollfd
#define __yasc_def_poll_pollfd
struct pollfd {
  int fd;
  short events;
  short revents;
};
#endif
typedef unsigned int nfds_t;
#ifndef __yasc_def_internal_syscall_io_read_context
#define __yasc_def_internal_syscall_io_read_context
typedef struct read_context {
  int fd;
  void * buf;
  size_t count;
  ssize_t * result;
} read_context;
#endif
#ifndef __yasc_def_internal_syscall_io_write_context
#define __yasc_def_internal_syscall_io_write_context
typedef struct write_context {
  int fd;
  const void * buf;
  size_t count;
  ssize_t * result;
} write_context;
#endif
#ifndef __yasc_def_internal_syscall_io_lseek_context
#define __yasc_def_internal_syscall_io_lseek_context
typedef struct lseek_context {
  int fd;
  off_t offset;
  int whence;
  off_t * result;
} lseek_context;
#endif
#ifndef __yasc_def_internal_syscall_io_lseek64_context
#define __yasc_def_internal_syscall_io_lseek64_context
typedef struct lseek64_context {
  int fd;
  long long offset;
  int whence;
  long long * result;
} lseek64_context;
#endif
#ifndef __yasc_def_internal_syscall_io_ioctl_context
#define __yasc_def_internal_syscall_io_ioctl_context
typedef struct ioctl_context {
  int fd;
  int op;
  ssize_t arg;
} ioctl_context;
#endif
#ifndef __yasc_def_internal_syscall_io_pipe_context
#define __yasc_def_internal_syscall_io_pipe_context
typedef struct pipe_context {
  int * fds;
  int flags;
} pipe_context;
#endif
#ifndef __yasc_def_internal_syscall_io_dup_context
#define __yasc_def_internal_syscall_io_dup_context
typedef struct dup_context {
  int fd;
  int newfd;
} dup_context;
#endif
#ifndef __yasc_def_internal_syscall_io_ftruncate_context
#define __yasc_def_internal_syscall_io_ftruncate_context
typedef struct ftruncate_context {
  int fd;
  off_t length;
} ftruncate_context;
#endif
#ifndef __yasc_def_internal_syscall_io_poll_context
#define __yasc_def_internal_syscall_io_poll_context
typedef struct poll_context {
  struct pollfd * fds;
  nfds_t nfds;
  int timeout;
} poll_context;
#endif
struct stat;
struct dirent;
struct timespec;
struct statvfs;
#ifndef __yasc_def_internal_syscall_fs_stat_context
#define __yasc_def_internal_syscall_fs_stat_context
typedef struct stat_context {
  const char * pathname;
  struct stat * statbuf;
  int fd;
  uint8_t follow_links;
} stat_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_fstat_context
#define __yasc_def_internal_syscall_fs_fstat_context
typedef struct fstat_context {
  int fd;
  struct stat * buf;
} fstat_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_statvfs_context
#define __yasc_def_internal_syscall_fs_statvfs_context
typedef struct statvfs_context {
  const char * path;
  int fd;
  struct statvfs * buf;
} statvfs_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_getdents_context
#define __yasc_def_internal_syscall_fs_getdents_context
typedef struct getdents_context {
  int fd;
  struct dirent * dirp;
  size_t count;
  ssize_t * result;
} getdents_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_mkdir_context
#define __yasc_def_internal_syscall_fs_mkdir_context
typedef struct mkdir_context {
  const char * path;
  mode_t mode;
  int fd;
} mkdir_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_link_context
#define __yasc_def_internal_syscall_fs_link_context
typedef struct link_context {
  int olddirfd;
  const char * oldpath;
  int newdirfd;
  const char * newpath;
  int flags;
} link_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_symlink_context
#define __yasc_def_internal_syscall_fs_symlink_context
typedef struct symlink_context {
  const char * target;
  int dirfd;
  const char * linkpath;
} symlink_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_readlink_context
#define __yasc_def_internal_syscall_fs_readlink_context
typedef struct readlink_context {
  const char * pathname;
  char * buf;
  size_t bufsiz;
  int fd;
} readlink_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_rename_context
#define __yasc_def_internal_syscall_fs_rename_context
typedef struct rename_context {
  int olddirfd;
  const char * oldpath;
  int newdirfd;
  const char * newpath;
  unsigned int flags;
} rename_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_unlink_context
#define __yasc_def_internal_syscall_fs_unlink_context
typedef struct unlink_context {
  int dirfd;
  const char * pathname;
  int flags;
} unlink_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_remove_context
#define __yasc_def_internal_syscall_fs_remove_context
typedef struct remove_context {
  const char * pathname;
} remove_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_realpath_context
#define __yasc_def_internal_syscall_fs_realpath_context
typedef struct realpath_context {
  const char * path;
  char * resolved_path;
} realpath_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_access_context
#define __yasc_def_internal_syscall_fs_access_context
typedef struct access_context {
  const char * pathname;
  int mode;
  int dirfd;
  int flags;
} access_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_utimensat_context
#define __yasc_def_internal_syscall_fs_utimensat_context
typedef struct utimensat_context {
  const char * pathname;
  const struct timespec * times;
  int fd;
  int flags;
} utimensat_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_chmod_context
#define __yasc_def_internal_syscall_fs_chmod_context
typedef struct chmod_context {
  const char * path;
  int fd;
  mode_t mode;
  int flags;
} chmod_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_chown_context
#define __yasc_def_internal_syscall_fs_chown_context
typedef struct chown_context {
  const char * path;
  int fd;
  uid_t uid;
  gid_t gid;
  int flags;
} chown_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_mount_context
#define __yasc_def_internal_syscall_fs_mount_context
typedef struct mount_context {
  const char * source;
  const char * target;
  const char * filesystemtype;
  unsigned long mountflags;
  const void * data;
} mount_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_umount_context
#define __yasc_def_internal_syscall_fs_umount_context
typedef struct umount_context {
  const char * target;
  int flags;
} umount_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_getcwd_context
#define __yasc_def_internal_syscall_fs_getcwd_context
typedef struct getcwd_context {
  char * buf;
  size_t size;
  char * * result;
} getcwd_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_chdir_context
#define __yasc_def_internal_syscall_fs_chdir_context
typedef struct chdir_context {
  const char * path;
} chdir_context;
#endif
#ifndef __yasc_def_internal_syscall_fs_fchdir_context
#define __yasc_def_internal_syscall_fs_fchdir_context
typedef struct fchdir_context {
  int fd;
} fchdir_context;
#endif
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
struct timeval;
struct timezone;
struct timespec;
#ifndef __yasc_def_internal_syscall_clock_gettimeofday_context
#define __yasc_def_internal_syscall_clock_gettimeofday_context
typedef struct gettimeofday_context {
  struct timeval * tv;
  struct timezone * tz;
} gettimeofday_context;
#endif
#ifndef __yasc_def_internal_syscall_clock_settimeofday_context
#define __yasc_def_internal_syscall_clock_settimeofday_context
typedef struct settimeofday_context {
  const struct timeval * tv;
  const struct timezone * tz;
} settimeofday_context;
#endif
#ifndef __yasc_def_internal_syscall_clock_nanosleep_context
#define __yasc_def_internal_syscall_clock_nanosleep_context
typedef struct nanosleep_context {
  const struct timespec * req;
  struct timespec * rem;
} nanosleep_context;
#endif
#ifndef __yasc_def_internal_syscall_clock_time_context
#define __yasc_def_internal_syscall_clock_time_context
typedef struct time_context {
  time_t * timep;
  time_t * result;
} time_context;
#endif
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
#ifndef __yasc_def_sys_perf_perf_syscall_entry
#define __yasc_def_sys_perf_perf_syscall_entry
typedef struct perf_syscall_entry {
  unsigned int syscall_id;
  unsigned int call_count;
  unsigned long long total_cycles;
  unsigned long long handler_cycles;
  unsigned int max_cycles;
  unsigned int bytes;
} perf_syscall_entry;
#endif
#ifndef __yasc_def_sys_perf_perf_dump_context
#define __yasc_def_sys_perf_perf_dump_context
typedef struct perf_dump_context {
  perf_syscall_entry * entries;
  int max_entries;
  int * num_entries;
  int reset;
  unsigned int cycles_per_us;
  unsigned int dropped;
  unsigned long long load_us;
} perf_dump_context;
#endif
#ifndef __yasc_def_internal_syscall_diag_klog_ctl_context
#define __yasc_def_internal_syscall_diag_klog_ctl_context
typedef struct klog_ctl_context {
  int enable;
} klog_ctl_context;
#endif
#endif

#endif
