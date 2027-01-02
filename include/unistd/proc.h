// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* stdint: */
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>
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

/* C header of yasc module unistd.proc (proc.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_UNISTD_PROC_H
#define YASC_MODULE_UNISTD_PROC_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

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

#ifndef YASC_MODULE_UNISTD_PROC_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import unistd.proc
#else
typedef int32_t pid_t;
extern char * * environ;
pid_t vfork(void);
__yasc_unimplemented("no MMU: use vfork() and exec") pid_t fork(void);
__yasc_unimplemented("no MMU: use vfork() and exec") pid_t _Fork(void);
int execve(char const * pathname, char * const argv[], char * const envp[]) __attribute__((__nonnull__(1, 2, 3)));
int execv(char const * path, char * const argv[]) __attribute__((__nonnull__(1, 2)));
int execvp(char const * cmd, char * const argv[]) __attribute__((__nonnull__(1, 2)));
int execl(char const * path, char const * arg0, ...) __attribute__((__nonnull__(1)));
int execle(char const * path, ...) __attribute__((__nonnull__(1)));
int execlp(char const * file, char const * arg0, ...) __attribute__((__nonnull__(1)));
__yasc_unimplemented("there is no exec of an open descriptor") int fexecve(int fd, char * const argv[], char * const envp[]) __attribute__((__nonnull__(2, 3)));
__attribute__((__noreturn__)) void _exit(int status);
pid_t getpid(void);
pid_t getppid(void);
__yasc_unimplemented("no process groups") pid_t getpgrp(void);
__yasc_unimplemented("no process groups") pid_t getpgid(pid_t pid);
__yasc_unimplemented("no process groups") int setpgid(pid_t pid, pid_t pgid);
__yasc_unimplemented("no sessions") pid_t setsid(void);
__yasc_unimplemented("no sessions") pid_t getsid(pid_t pid);
__yasc_unimplemented("no process groups") pid_t tcgetpgrp(int fd);
__yasc_unimplemented("no process groups") int tcsetpgrp(int fd, pid_t pgrp);
__yasc_unimplemented("no scheduler priorities") int nice(int incr);
__yasc_unimplemented("no timer signals") unsigned alarm(unsigned seconds);
int pause(void);
unsigned sleep(unsigned seconds);
int usleep(unsigned usec);
#endif

#endif
