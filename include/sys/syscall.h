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

/* C header of yasc module sys.syscall (syscall.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_SYSCALL_H
#define YASC_MODULE_SYS_SYSCALL_H
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/_attrs.h>
#include <sys/syscall_ids.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_attr
#ifdef __TINYC__
#define __yasc_attr(...) __attribute__((__VA_ARGS__))
#else
#define __yasc_attr(...)
#endif
#endif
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

#define RENAME_NOREPLACE (1 << 0)
#define RENAME_EXCHANGE (1 << 1)
#define RENAME_WHITEOUT (1 << 2)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr SYS_renameat2
#pragma tcc yasc_constexpr RENAME_NOREPLACE
#pragma tcc yasc_constexpr RENAME_EXCHANGE
#pragma tcc yasc_constexpr RENAME_WHITEOUT
#endif

#ifdef __YASC__
#pragma yasc import sys.syscall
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
typedef struct read_context {
  int fd;
  void * buf;
  size_t count;
  ssize_t * result;
} read_context;
typedef struct write_context {
  int fd;
  const void * buf;
  size_t count;
  ssize_t * result;
} write_context;
typedef struct lseek_context {
  int fd;
  off_t offset;
  int whence;
  off_t * result;
} lseek_context;
typedef struct lseek64_context {
  int fd;
  long long offset;
  int whence;
  long long * result;
} lseek64_context;
typedef struct ioctl_context {
  int fd;
  int op;
  ssize_t arg;
} ioctl_context;
typedef struct pipe_context {
  int * fds;
  int flags;
} pipe_context;
typedef struct dup_context {
  int fd;
  int newfd;
} dup_context;
typedef struct ftruncate_context {
  int fd;
  off_t length;
} ftruncate_context;
struct stat;
struct dirent;
struct timespec;
struct statvfs;
typedef struct stat_context {
  const char * pathname;
  struct stat * statbuf;
  int fd;
  uint8_t follow_links;
} stat_context;
typedef struct fstat_context {
  int fd;
  struct stat * buf;
} fstat_context;
typedef struct statvfs_context {
  const char * path;
  int fd;
  struct statvfs * buf;
} statvfs_context;
typedef struct getdents_context {
  int fd;
  struct dirent * dirp;
  size_t count;
  ssize_t * result;
} getdents_context;
typedef struct mkdir_context {
  const char * path;
  mode_t mode;
  int fd;
} mkdir_context;
typedef struct link_context {
  int olddirfd;
  const char * oldpath;
  int newdirfd;
  const char * newpath;
  int flags;
} link_context;
typedef struct symlink_context {
  const char * target;
  int dirfd;
  const char * linkpath;
} symlink_context;
typedef struct readlink_context {
  const char * pathname;
  char * buf;
  size_t bufsiz;
  int fd;
} readlink_context;
typedef struct rename_context {
  int olddirfd;
  const char * oldpath;
  int newdirfd;
  const char * newpath;
  unsigned int flags;
} rename_context;
typedef struct unlink_context {
  int dirfd;
  const char * pathname;
  int flags;
} unlink_context;
typedef struct remove_context {
  const char * pathname;
} remove_context;
typedef struct realpath_context {
  const char * path;
  char * resolved_path;
} realpath_context;
typedef struct access_context {
  const char * pathname;
  int mode;
  int dirfd;
  int flags;
} access_context;
typedef struct utimensat_context {
  const char * pathname;
  const struct timespec * times;
  int fd;
  int flags;
} utimensat_context;
typedef struct chmod_context {
  const char * path;
  int fd;
  mode_t mode;
  int flags;
} chmod_context;
typedef struct chown_context {
  const char * path;
  int fd;
  uid_t uid;
  gid_t gid;
  int flags;
} chown_context;
typedef struct mount_context {
  const char * source;
  const char * target;
  const char * filesystemtype;
  unsigned long mountflags;
  const void * data;
} mount_context;
typedef struct umount_context {
  const char * target;
  int flags;
} umount_context;
typedef struct getcwd_context {
  char * buf;
  size_t size;
  char * * result;
} getcwd_context;
typedef struct chdir_context {
  const char * path;
} chdir_context;
typedef struct fchdir_context {
  int fd;
} fchdir_context;
struct rlimit;
typedef struct kill_context {
  pid_t pid;
  int sig;
} kill_context;
typedef struct waitpid_context {
  pid_t pid;
  int * status;
  int options;
} waitpid_context;
typedef struct execve_context {
  const char * filename;
  const char * const * const argv;
  const char * const * const envp;
} execve_context;
typedef struct prlimit_context {
  pid_t pid;
  int resource;
  const struct rlimit * new_limit;
  struct rlimit * old_limit;
} prlimit_context;
typedef struct setgid_context {
  gid_t gid;
} setgid_context;
typedef struct getgroups_context {
  int size;
  gid_t * list;
} getgroups_context;
typedef struct setgroups_context {
  size_t size;
  const gid_t * list;
} setgroups_context;
typedef struct setuid_context {
  uid_t uid;
} setuid_context;
typedef struct vfork_context {
  pid_t * pid __yasc_attr(__yasc_view__);
  void * lr;
  void * r9;
  void * sp;
  uint32_t is_fpu_used;
} vfork_context;
typedef struct ptrace_context {
  int request;
  pid_t pid;
  void * addr;
  void * data;
} ptrace_context;
typedef struct munmap_context {
  void * addr;
  int length;
} munmap_context;
typedef struct mremap_context {
  void * addr;
  int old_length;
  int new_length;
  int flags;
  void * * result __yasc_attr(__yasc_view__);
} mremap_context;
typedef struct mprotect_context {
  void * addr;
  size_t length;
  int prot;
} mprotect_context;
struct timeval;
struct timezone;
struct timespec;
typedef struct gettimeofday_context {
  struct timeval * tv;
  struct timezone * tz;
} gettimeofday_context;
typedef struct settimeofday_context {
  const struct timeval * tv;
  const struct timezone * tz;
} settimeofday_context;
typedef struct nanosleep_context {
  const struct timespec * req;
  struct timespec * rem;
} nanosleep_context;
typedef struct time_context {
  time_t * timep;
  time_t * result;
} time_context;
typedef struct dlopen_context {
  const char * path;
  int flags;
  void * * result;
} dlopen_context;
typedef struct dlclose_context {
  void * handle;
} dlclose_context;
typedef struct dlsym_context {
  const void * handle;
  const char * symbol __yasc_attr(__yasc_view__) __yasc_attr(__yasc_maybe__);
  void * * result __yasc_attr(__yasc_view__);
} dlsym_context;
struct sysinfo;
struct utsname;
typedef struct sysinfo_context {
  struct sysinfo * info;
} sysinfo_context;
typedef struct uname_context {
  struct utsname * buf;
} uname_context;
typedef struct sysconf_context {
  int name;
  long * result;
} sysconf_context;
typedef struct getentropy_context {
  void * buffer;
  size_t length;
} getentropy_context;
typedef struct reboot_context {
  int cmd;
} reboot_context;
typedef struct klog_ctl_context {
  int enable;
} klog_ctl_context;
typedef struct perf_syscall_entry {
  unsigned int syscall_id;
  unsigned int call_count;
  unsigned long long total_cycles;
  unsigned long long handler_cycles;
  unsigned int max_cycles;
  unsigned int bytes;
} perf_syscall_entry;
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

#endif
