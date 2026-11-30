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

/* C header of yasc module syscalls (syscalls.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYSCALLS_H
#define YASC_MODULE_SYSCALLS_H
#include <sys/types.h>
#include <fcntl.h>

#ifdef __YASC__
#pragma yasc import syscalls
#else
int trigger_syscall(int number, void const * args);
long syscall(long number, ...);
int kill(pid_t pid, int sig);
int close(int fd);
ssize_t write(int fd, void const * buf, size_t n);
pid_t _vfork_process(void * lr, void * r9, void * sp, uint32_t is_fpu_used) __attribute__((__nonnull__(1, 2, 3)));
char * getcwd(char buf[], size_t size);
off_t lseek(int fd, off_t offset, int whence);
off64_t lseek64(int fd, off64_t offset, int whence);
int isatty(int fd);
ssize_t getdents(int fd, struct dirent * de, size_t len) __attribute__((__nonnull__(2)));
time_t time(time_t * timep);
int nanosleep(struct timespec const * req, struct timespec * rem) __attribute__((__nonnull__(1)));
int chdir(char const * path) __attribute__((__nonnull__(1)));
int fchdir(int fd);
int fsync(int fd);
int fdatasync(int fd);
#endif

#endif
