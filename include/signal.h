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

/* syscalls: */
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

/* C header of yasc module signal (signal.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SIGNAL_H
#define YASC_MODULE_SIGNAL_H
#include <sys/types.h>
#include <fcntl.h>
#include <sys/ucontext.h>

#define NSIG 32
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
#define SIGFPE 8
#define SIGKILL 9
#define SIGSEGV 11
#define SIGPIPE 13
#define SIGALRM 14
#define SIGTERM 15
#define SIGUNUSED 31
#define SIGBUS 7
#define SIGUSR1 10
#define SIGUSR2 12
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
#define SIG_BLOCK 0
#define SIG_UNBLOCK 1
#define SIG_SETMASK 2
#define FPE_INTDIV 1
#define FPE_FLTDIV 2
#define SIGCLD SIGCHLD
#define SIGPOLL SIGIO
#define SA_NOCLDSTOP 0x0001
#define SA_NOCLDWAIT 0x0002
#define SA_NODEFER 0x0004
#define SA_ONSTACK 0x0008
#define SA_RESETHAND 0x0010
#define SA_RESTART 0x0020
#define SA_RESTORER 0x0040
#define SA_SIGINFO 0x0080
#define SA_UNSUPPORTED 0x0100
#define SA_EXPOSE_TAGBITS 0x0200
#define SIG_ERR ((void (*)(int))-1)
#define SIG_DFL ((void (*)(int))0)
#define SIG_IGN ((void (*)(int))1)
#define SIG_HOLD ((void (*)(int))2)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr NSIG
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
#pragma tcc yasc_constexpr SIGFPE
#pragma tcc yasc_constexpr SIGKILL
#pragma tcc yasc_constexpr SIGSEGV
#pragma tcc yasc_constexpr SIGPIPE
#pragma tcc yasc_constexpr SIGALRM
#pragma tcc yasc_constexpr SIGTERM
#pragma tcc yasc_constexpr SIGUNUSED
#pragma tcc yasc_constexpr SIGBUS
#pragma tcc yasc_constexpr SIGUSR1
#pragma tcc yasc_constexpr SIGUSR2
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
#pragma tcc yasc_constexpr SIG_BLOCK
#pragma tcc yasc_constexpr SIG_UNBLOCK
#pragma tcc yasc_constexpr SIG_SETMASK
#pragma tcc yasc_constexpr FPE_INTDIV
#pragma tcc yasc_constexpr FPE_FLTDIV
#pragma tcc yasc_constexpr SIGCLD
#pragma tcc yasc_constexpr SIGPOLL
#pragma tcc yasc_constexpr SA_NOCLDSTOP
#pragma tcc yasc_constexpr SA_NOCLDWAIT
#pragma tcc yasc_constexpr SA_NODEFER
#pragma tcc yasc_constexpr SA_ONSTACK
#pragma tcc yasc_constexpr SA_RESETHAND
#pragma tcc yasc_constexpr SA_RESTART
#pragma tcc yasc_constexpr SA_RESTORER
#pragma tcc yasc_constexpr SA_SIGINFO
#pragma tcc yasc_constexpr SA_UNSUPPORTED
#pragma tcc yasc_constexpr SA_EXPOSE_TAGBITS
#pragma tcc yasc_constexpr SIG_ERR
#pragma tcc yasc_constexpr SIG_DFL
#pragma tcc yasc_constexpr SIG_IGN
#pragma tcc yasc_constexpr SIG_HOLD
#endif

#ifdef __YASC__
#pragma yasc import signal
#else
int kill(pid_t pid, int sig);
typedef void(* sighandler_t) (int);
typedef char sig_atomic_t;
typedef struct siginfo {
  int si_code;
} siginfo_t;
typedef struct sigaction {
  void(* sa_handler) (int);
  sigset_t sa_mask;
  int sa_flags;
  void(* sa_restorer) (void);
  int sa_sigaction;
} sigaction_t;
union sigval {
  int sival_int;
  void * sival_ptr;
};
struct sigevent {
  int sigev_notify;
  int sigev_signo;
  union sigval sigev_value;
  void(* sigev_notify_function) (union sigval);
  pthread_attr_t * sigev_notify_attributes;
};
extern const char * const sys_siglist[];
extern const char * const sys_signame[];
int raise(int sig);
int sigaction(int sig, struct sigaction const * sa, struct sigaction * old_sa);
sighandler_t signal(int sig, sighandler_t func);
int sigemptyset(sigset_t * set) __attribute__((__nonnull__(1)));
int sigaddset(sigset_t * set, int signum) __attribute__((__nonnull__(1)));
int sigprocmask(int howm, sigset_t const * set, sigset_t * oldset);
int sigsuspend(sigset_t const * mask) __attribute__((__nonnull__(1)));
int sigfillset(sigset_t * set) __attribute__((__nonnull__(1)));
int sigdelset(sigset_t * set, int signum) __attribute__((__nonnull__(1)));
int sigismember(sigset_t const * set, int signum);
int sigpending(void);
int pthread_sigmask(int howm, sigset_t const * set, sigset_t * oldset) __attribute__((__nonnull__(3)));
#endif

#endif
