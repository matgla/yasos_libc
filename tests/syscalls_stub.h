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

#include "fff.h"

#include "../include/private/internal/__syscall.h"

/* sys_open's arguments as the kernel reads them.  fcntl.yc exports its copy
 * now; a host build (no libc <fcntl.h> module) spells it out.  Include
 * <fcntl.h> before this header. */
#ifndef YASC_MODULE_FCNTL_H
typedef struct open_context {
  const char *path __yl_view_maybe;
  int flags;
  int mode;
  int fd;
} open_context;
#endif

/* sys_mmap's arguments: libc's <sys/mman.h> (sys/mman.yc) exports them; a
 * host build reads the host's <sys/mman.h>, which has none.  Include
 * <sys/mman.h> before this header. */
#ifndef YASC_MODULE_SYS_MMAN_H
typedef struct mmap_context {
  void *addr;
  int length;
  int prot;
  int flags;
  int fd;
  int offset;
  void **result;
} mmap_context;
#endif

DECLARE_FAKE_VOID_FUNC(trigger_supervisor_call, int, const void *,
                       syscall_result *)

typedef struct syscall_context {
  int number;
  void *args;
  syscall_result *result;
} syscall_context;
