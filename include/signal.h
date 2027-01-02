// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>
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

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* sys.ucontext: */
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

/* C header of yasc module signal (signal.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SIGNAL_H
#define YASC_MODULE_SIGNAL_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>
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

#ifndef YASC_MODULE_SIGNAL_BLOCKS



#define NSIG 32
#define SIG2STR_MAX 8
#define SIGEV_SIGNAL 0
#define SIGEV_NONE 1
#define SIGEV_THREAD 2
#define SIGHUP 1
#define SIGINT 2
#define SIGQUIT 3
#define SIGILL 4
#define SIGTRAP 5
#define SIGABRT 6
#define SIGIOT 6
#define SIGBUS 7
#define SIGFPE 8
#define SIGKILL 9
#define SIGUSR1 10
#define SIGSEGV 11
#define SIGUSR2 12
#define SIGPIPE 13
#define SIGALRM 14
#define SIGTERM 15
#define SIGSTKFLT 16
#define SIGCHLD 17
#define SIGCONT 18
#define SIGSTOP 19
#define SIGTSTP 20
#define SIGTTIN 21
#define SIGTTOU 22
#define SIGURG 23
#define SIGXCPU 24
#define SIGXFSZ 25
#define SIGVTALRM 26
#define SIGPROF 27
#define SIGWINCH 28
#define SIGIO 29
#define SIGPWR 30
#define SIGSYS 31
#define SIGCLD SIGCHLD
#define SIGPOLL SIGIO
#define SIG_BLOCK 0
#define SIG_UNBLOCK 1
#define SIG_SETMASK 2
#define SA_NOCLDSTOP 0x0001
#define SA_NOCLDWAIT 0x0002
#define SA_NODEFER 0x0004
#define SA_ONSTACK 0x0008
#define SA_RESETHAND 0x0010
#define SA_RESTART 0x0020
#define SA_SIGINFO 0x0080
#define SS_ONSTACK 1
#define SS_DISABLE 2
#define MINSIGSTKSZ 2048
#define SIGSTKSZ 8192
#define SI_USER 0
#define SI_QUEUE (-1)
#define SI_TIMER (-2)
#define SI_MESGQ (-3)
#define SI_ASYNCIO (-4)
#define ILL_ILLOPC 1
#define ILL_ILLOPN 2
#define ILL_ILLADR 3
#define ILL_ILLTRP 4
#define ILL_PRVOPC 5
#define ILL_PRVREG 6
#define ILL_COPROC 7
#define ILL_BADSTK 8
#define FPE_INTDIV 1
#define FPE_INTOVF 2
#define FPE_FLTDIV 3
#define FPE_FLTOVF 4
#define FPE_FLTUND 5
#define FPE_FLTRES 6
#define FPE_FLTINV 7
#define FPE_FLTSUB 8
#define SEGV_MAPERR 1
#define SEGV_ACCERR 2
#define BUS_ADRALN 1
#define BUS_ADRERR 2
#define BUS_OBJERR 3
#define TRAP_BRKPT 1
#define TRAP_TRACE 2
#define CLD_EXITED 1
#define CLD_KILLED 2
#define CLD_DUMPED 3
#define CLD_TRAPPED 4
#define CLD_STOPPED 5
#define CLD_CONTINUED 6
#define SIG_ERR ((void (*)(int))-1)
#define SIG_DFL ((void (*)(int))0)
#define SIG_IGN ((void (*)(int))1)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr NSIG
#pragma tcc yasc_constexpr SIG2STR_MAX
#pragma tcc yasc_constexpr SIGEV_SIGNAL
#pragma tcc yasc_constexpr SIGEV_NONE
#pragma tcc yasc_constexpr SIGEV_THREAD
#pragma tcc yasc_constexpr SIGHUP
#pragma tcc yasc_constexpr SIGINT
#pragma tcc yasc_constexpr SIGQUIT
#pragma tcc yasc_constexpr SIGILL
#pragma tcc yasc_constexpr SIGTRAP
#pragma tcc yasc_constexpr SIGABRT
#pragma tcc yasc_constexpr SIGIOT
#pragma tcc yasc_constexpr SIGBUS
#pragma tcc yasc_constexpr SIGFPE
#pragma tcc yasc_constexpr SIGKILL
#pragma tcc yasc_constexpr SIGUSR1
#pragma tcc yasc_constexpr SIGSEGV
#pragma tcc yasc_constexpr SIGUSR2
#pragma tcc yasc_constexpr SIGPIPE
#pragma tcc yasc_constexpr SIGALRM
#pragma tcc yasc_constexpr SIGTERM
#pragma tcc yasc_constexpr SIGSTKFLT
#pragma tcc yasc_constexpr SIGCHLD
#pragma tcc yasc_constexpr SIGCONT
#pragma tcc yasc_constexpr SIGSTOP
#pragma tcc yasc_constexpr SIGTSTP
#pragma tcc yasc_constexpr SIGTTIN
#pragma tcc yasc_constexpr SIGTTOU
#pragma tcc yasc_constexpr SIGURG
#pragma tcc yasc_constexpr SIGXCPU
#pragma tcc yasc_constexpr SIGXFSZ
#pragma tcc yasc_constexpr SIGVTALRM
#pragma tcc yasc_constexpr SIGPROF
#pragma tcc yasc_constexpr SIGWINCH
#pragma tcc yasc_constexpr SIGIO
#pragma tcc yasc_constexpr SIGPWR
#pragma tcc yasc_constexpr SIGSYS
#pragma tcc yasc_constexpr SIGCLD
#pragma tcc yasc_constexpr SIGPOLL
#pragma tcc yasc_constexpr SIG_BLOCK
#pragma tcc yasc_constexpr SIG_UNBLOCK
#pragma tcc yasc_constexpr SIG_SETMASK
#pragma tcc yasc_constexpr SA_NOCLDSTOP
#pragma tcc yasc_constexpr SA_NOCLDWAIT
#pragma tcc yasc_constexpr SA_NODEFER
#pragma tcc yasc_constexpr SA_ONSTACK
#pragma tcc yasc_constexpr SA_RESETHAND
#pragma tcc yasc_constexpr SA_RESTART
#pragma tcc yasc_constexpr SA_SIGINFO
#pragma tcc yasc_constexpr SS_ONSTACK
#pragma tcc yasc_constexpr SS_DISABLE
#pragma tcc yasc_constexpr MINSIGSTKSZ
#pragma tcc yasc_constexpr SIGSTKSZ
#pragma tcc yasc_constexpr SI_USER
#pragma tcc yasc_constexpr SI_QUEUE
#pragma tcc yasc_constexpr SI_TIMER
#pragma tcc yasc_constexpr SI_MESGQ
#pragma tcc yasc_constexpr SI_ASYNCIO
#pragma tcc yasc_constexpr ILL_ILLOPC
#pragma tcc yasc_constexpr ILL_ILLOPN
#pragma tcc yasc_constexpr ILL_ILLADR
#pragma tcc yasc_constexpr ILL_ILLTRP
#pragma tcc yasc_constexpr ILL_PRVOPC
#pragma tcc yasc_constexpr ILL_PRVREG
#pragma tcc yasc_constexpr ILL_COPROC
#pragma tcc yasc_constexpr ILL_BADSTK
#pragma tcc yasc_constexpr FPE_INTDIV
#pragma tcc yasc_constexpr FPE_INTOVF
#pragma tcc yasc_constexpr FPE_FLTDIV
#pragma tcc yasc_constexpr FPE_FLTOVF
#pragma tcc yasc_constexpr FPE_FLTUND
#pragma tcc yasc_constexpr FPE_FLTRES
#pragma tcc yasc_constexpr FPE_FLTINV
#pragma tcc yasc_constexpr FPE_FLTSUB
#pragma tcc yasc_constexpr SEGV_MAPERR
#pragma tcc yasc_constexpr SEGV_ACCERR
#pragma tcc yasc_constexpr BUS_ADRALN
#pragma tcc yasc_constexpr BUS_ADRERR
#pragma tcc yasc_constexpr BUS_OBJERR
#pragma tcc yasc_constexpr TRAP_BRKPT
#pragma tcc yasc_constexpr TRAP_TRACE
#pragma tcc yasc_constexpr CLD_EXITED
#pragma tcc yasc_constexpr CLD_KILLED
#pragma tcc yasc_constexpr CLD_DUMPED
#pragma tcc yasc_constexpr CLD_TRAPPED
#pragma tcc yasc_constexpr CLD_STOPPED
#pragma tcc yasc_constexpr CLD_CONTINUED
#pragma tcc yasc_constexpr SIG_ERR
#pragma tcc yasc_constexpr SIG_DFL
#pragma tcc yasc_constexpr SIG_IGN
#endif
#endif

#ifdef __YASC__
#pragma yasc import signal
#else
typedef __SIZE_TYPE__ size_t;
typedef uint16_t uid_t;
typedef int32_t pid_t;
typedef unsigned long pthread_t;
#ifndef __yasc_def_sys_types_pthread_attr
#define __yasc_def_sys_types_pthread_attr
typedef struct pthread_attr {
  long __data[8];
} pthread_attr_t;
#endif
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
#ifndef __yasc_def_sys_ucontext_sigset
#define __yasc_def_sys_ucontext_sigset
typedef struct sigset {
  unsigned long __bits[128 / sizeof(long)];
} sigset_t;
#endif
#ifndef __yasc_def_sys_ucontext_mcontext
#define __yasc_def_sys_ucontext_mcontext
typedef struct mcontext {
  uint32_t arm_pc;
  uint32_t arm_lr;
  uint32_t arm_fp;
} mcontext_t;
#endif
#ifndef __yasc_def_sys_ucontext_stack_t
#define __yasc_def_sys_ucontext_stack_t
typedef struct {
  void * ss_sp;
  int ss_flags;
  size_t ss_size;
} stack_t;
#endif
struct ucontext_t;
#ifndef __yasc_def_sys_ucontext_ucontext
#define __yasc_def_sys_ucontext_ucontext
typedef struct ucontext {
  struct ucontext_t * uc_link;
  sigset_t uc_sigmask;
  stack_t uc_stack;
  mcontext_t uc_mcontext;
} ucontext_t;
#endif
typedef void(* sighandler_t) (int);
typedef char sig_atomic_t;
#ifndef __yasc_def_signal_sigval
#define __yasc_def_signal_sigval
union sigval {
  int sival_int;
  void * sival_ptr;
};
#endif
#ifndef __yasc_def_signal_sigevent
#define __yasc_def_signal_sigevent
struct sigevent {
  int sigev_notify;
  int sigev_signo;
  union sigval sigev_value;
  void(* sigev_notify_function) (union sigval);
  pthread_attr_t * sigev_notify_attributes;
};
#endif
#ifndef __yasc_def_signal_siginfo
#define __yasc_def_signal_siginfo
typedef struct siginfo {
  int si_signo;
  int si_code;
  int si_errno;
  pid_t si_pid;
  uid_t si_uid;
  void * si_addr;
  int si_status;
  union sigval si_value;
} siginfo_t;
#endif
#ifndef __yasc_def_signal_sigaction
#define __yasc_def_signal_sigaction
struct sigaction {
  union {
    sighandler_t sa_handler;
    void(* sa_sigaction) (int, siginfo_t *, void *);
  };
  sigset_t sa_mask;
  int sa_flags;
  void(* sa_restorer) (void);
};
#endif
extern const char * const sys_siglist[];
extern const char * const sys_signame[];
int sigaction(int sig, struct sigaction const * act, struct sigaction * old_act);
sighandler_t signal(int sig, sighandler_t func);
__yasc_unimplemented("no alternate signal stacks") int sigaltstack(stack_t const * stack, stack_t * old_stack);
int kill(pid_t pid, int sig);
int raise(int sig);
__yasc_unimplemented("no process groups") int killpg(pid_t pgrp, int sig);
__yasc_unimplemented("no threads: use kill()") int pthread_kill(pthread_t thread, int sig);
__yasc_unimplemented("signals carry no value: use kill()") int sigqueue(pid_t pid, int sig, union sigval value);
int sigemptyset(sigset_t * set) __attribute__((__nonnull__(1)));
int sigfillset(sigset_t * set) __attribute__((__nonnull__(1)));
int sigaddset(sigset_t * set, int signum) __attribute__((__nonnull__(1)));
int sigdelset(sigset_t * set, int signum) __attribute__((__nonnull__(1)));
int sigismember(sigset_t const * set, int signum);
int sigprocmask(int how, sigset_t const * set, sigset_t * old_set);
int pthread_sigmask(int how, sigset_t const * set, sigset_t * old_set);
int sigpending(sigset_t * set) __attribute__((__nonnull__(1)));
__yasc_unimplemented("no signal delivery") int sigsuspend(sigset_t const * mask) __attribute__((__nonnull__(1)));
__yasc_unimplemented("no signal delivery") int sigwait(sigset_t const * set, int * sig) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("no signal delivery") int sigwaitinfo(sigset_t const * set, siginfo_t * info) __attribute__((__nonnull__(1)));
__yasc_unimplemented("no signal delivery") int sigtimedwait(sigset_t const * set, siginfo_t * info, struct timespec const * timeout) __attribute__((__nonnull__(1, 3)));
__yasc_unimplemented("not written: use sys_siglist") void psignal(int sig, char const * message);
__yasc_unimplemented("not written: use sys_siglist") void psiginfo(siginfo_t const * info, char const * message) __attribute__((__nonnull__(1)));
__yasc_unimplemented("not written: use sys_signame") int sig2str(int sig, char str[8]) __attribute__((__nonnull__(2)));
__yasc_unimplemented("not written: use sys_signame") int str2sig(char const * str, int * sig) __attribute__((__nonnull__(1, 2)));
#endif

#endif
