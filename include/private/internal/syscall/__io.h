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

/* C header of yasc module internal.syscall.io (io.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_INTERNAL_SYSCALL_IO_H
#define YASC_MODULE_INTERNAL_SYSCALL_IO_H
#include <private/internal/syscall/__core.h>


#ifdef __YASC__
#pragma yasc import internal.syscall.io
#else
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
#endif

#endif
