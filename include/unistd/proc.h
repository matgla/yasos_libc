// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module unistd.proc (proc.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_UNISTD_PROC_H
#define YASC_MODULE_UNISTD_PROC_H
#include <sys/types.h>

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

#ifdef __YASC__
#pragma yasc import unistd.proc
#else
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
int sleep(int n);
int usleep(int n);
#endif

#endif
