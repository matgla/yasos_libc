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

/* fcntl: */
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/* C header of yasc module unistd (unistd.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_UNISTD_H
#define YASC_MODULE_UNISTD_H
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

#ifndef YASC_MODULE_UNISTD_BLOCKS



#define SEEK_DATA 3
#define SEEK_HOLE 4
#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2
#define F_ULOCK 0
#define F_LOCK 1
#define F_TLOCK 2
#define F_TEST 3
#define POSIX_CLOSE_RESTART 0

#define O_CLOFORK 040000000
#define O_CLOEXEC 02000000
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

#define R_OK 4
#define W_OK 2
#define X_OK 1
#define F_OK 0

#define _POSIX_VERSION 200112L
#define _POSIX2_VERSION 200112L
#define _XOPEN_VERSION 600
#define _POSIX_ADVISORY_INFO -1
#define _POSIX_ASYNCHRONOUS_IO -1
#define _POSIX_BARRIERS -1
#define _POSIX_CHOWN_RESTRICTED -1
#define _POSIX_CLOCK_SELECTION -1
#define _POSIX_CPUTIME -1
#define _POSIX_DEVICE_CONTROL -1
#define _POSIX_FSYNC -1
#define _POSIX_IPV6 -1
#define _POSIX_JOB_CONTROL -1
#define _POSIX_MAPPED_FILES -1
#define _POSIX_MEMLOCK -1
#define _POSIX_MEMLOCK_RANGE -1
#define _POSIX_MEMORY_PROTECTION -1
#define _POSIX_MESSAGE_PASSING -1
#define _POSIX_MONOTONIC_CLOCK -1
#define _POSIX_NO_TRUNC -1
#define _POSIX_PRIORITIZED_IO -1
#define _POSIX_PRIORITY_SCHEDULING -1
#define _POSIX_RAW_SOCKETS -1
#define _POSIX_READER_WRITER_LOCKS -1
#define _POSIX_REALTIME_SIGNALS -1
#define _POSIX_REGEXP 1
#define _POSIX_SAVED_IDS -1
#define _POSIX_SEMAPHORES -1
#define _POSIX_SHARED_MEMORY_OBJECTS -1
#define _POSIX_SHELL 1
#define _POSIX_SPAWN -1
#define _POSIX_SPIN_LOCKS -1
#define _POSIX_SPORADIC_SERVER -1
#define _POSIX_SYNCHRONIZED_IO -1
#define _POSIX_THREAD_ATTR_STACKADDR -1
#define _POSIX_THREAD_ATTR_STACKSIZE -1
#define _POSIX_THREAD_CPUTIME -1
#define _POSIX_THREAD_PRIO_INHERIT -1
#define _POSIX_THREAD_PRIO_PROTECT -1
#define _POSIX_THREAD_PRIORITY_SCHEDULING -1
#define _POSIX_THREAD_PROCESS_SHARED -1
#define _POSIX_THREAD_ROBUST_PRIO_INHERIT -1
#define _POSIX_THREAD_ROBUST_PRIO_PROTECT -1
#define _POSIX_THREAD_SAFE_FUNCTIONS -1
#define _POSIX_THREAD_SPORADIC_SERVER -1
#define _POSIX_THREADS -1
#define _POSIX_TIMEOUTS -1
#define _POSIX_TIMERS -1
#define _POSIX_TYPED_MEMORY_OBJECTS -1
#define _POSIX_V7_ILP32_OFF32 -1
#define _POSIX_V7_ILP32_OFFBIG -1
#define _POSIX_V7_LP64_OFF64 -1
#define _POSIX_V7_LPBIG_OFFBIG -1
#define _POSIX_V8_ILP32_OFF32 -1
#define _POSIX_V8_ILP32_OFFBIG -1
#define _POSIX_V8_LP64_OFF64 -1
#define _POSIX_V8_LPBIG_OFFBIG -1
#define _POSIX2_C_BIND -1
#define _POSIX2_C_DEV -1
#define _POSIX2_CHAR_TERM -1
#define _POSIX2_FORT_RUN -1
#define _POSIX2_LOCALEDEF -1
#define _POSIX2_SW_DEV -1
#define _POSIX2_UPE -1
#define _POSIX2_SYMLINKS -1
#define _XOPEN_CRYPT -1
#define _XOPEN_ENH_I18N -1
#define _XOPEN_REALTIME -1
#define _XOPEN_REALTIME_THREADS -1
#define _XOPEN_SHM -1
#define _XOPEN_UNIX -1
#define _XOPEN_UUCP -1
#define _POSIX_ASYNC_IO -1
#define _POSIX_FALLOC -1
#define _POSIX_PRIO_IO -1
#define _POSIX_SYNC_IO -1
#define _POSIX_TIMESTAMP_RESOLUTION -1
#define _POSIX_VDISABLE 0
#define _SC_ARG_MAX 1
#define _SC_PAGESIZE 2
#define _SC_CLK_TCK 3
#define _SC_NPROCESSORS_CONF 4
#define _SC_NGROUPS_MAX 5
#define _SC_2_C_BIND 6
#define _SC_2_C_DEV 7
#define _SC_2_CHAR_TERM 8
#define _SC_2_FORT_RUN 9
#define _SC_2_LOCALEDEF 10
#define _SC_2_SW_DEV 11
#define _SC_2_UPE 12
#define _SC_2_VERSION 13
#define _SC_ADVISORY_INFO 14
#define _SC_AIO_LISTIO_MAX 15
#define _SC_AIO_MAX 16
#define _SC_AIO_PRIO_DELTA_MAX 17
#define _SC_ASYNCHRONOUS_IO 18
#define _SC_ATEXIT_MAX 19
#define _SC_BARRIERS 20
#define _SC_BC_BASE_MAX 21
#define _SC_BC_DIM_MAX 22
#define _SC_BC_SCALE_MAX 23
#define _SC_BC_STRING_MAX 24
#define _SC_CHILD_MAX 25
#define _SC_CLOCK_SELECTION 26
#define _SC_COLL_WEIGHTS_MAX 27
#define _SC_CPUTIME 28
#define _SC_DELAYTIMER_MAX 29
#define _SC_DEVICE_CONTROL 30
#define _SC_EXPR_NEST_MAX 31
#define _SC_FSYNC 32
#define _SC_GETGR_R_SIZE_MAX 33
#define _SC_GETPW_R_SIZE_MAX 34
#define _SC_HOST_NAME_MAX 35
#define _SC_IOV_MAX 36
#define _SC_IPV6 37
#define _SC_JOB_CONTROL 38
#define _SC_LINE_MAX 39
#define _SC_LOGIN_NAME_MAX 40
#define _SC_MAPPED_FILES 41
#define _SC_MEMLOCK 42
#define _SC_MEMLOCK_RANGE 43
#define _SC_MEMORY_PROTECTION 44
#define _SC_MESSAGE_PASSING 45
#define _SC_MONOTONIC_CLOCK 46
#define _SC_MQ_OPEN_MAX 47
#define _SC_MQ_PRIO_MAX 48
#define _SC_NPROCESSORS_ONLN 49
#define _SC_NSIG 50
#define _SC_OPEN_MAX 51
#define _SC_PRIORITIZED_IO 52
#define _SC_PRIORITY_SCHEDULING 53
#define _SC_RAW_SOCKETS 54
#define _SC_RE_DUP_MAX 55
#define _SC_READER_WRITER_LOCKS 56
#define _SC_REALTIME_SIGNALS 57
#define _SC_REGEXP 58
#define _SC_RTSIG_MAX 59
#define _SC_SAVED_IDS 60
#define _SC_SEM_NSEMS_MAX 61
#define _SC_SEM_VALUE_MAX 62
#define _SC_SEMAPHORES 63
#define _SC_SHARED_MEMORY_OBJECTS 64
#define _SC_SHELL 65
#define _SC_SIGQUEUE_MAX 66
#define _SC_SPAWN 67
#define _SC_SPIN_LOCKS 68
#define _SC_SPORADIC_SERVER 69
#define _SC_SS_REPL_MAX 70
#define _SC_STREAM_MAX 71
#define _SC_SYMLOOP_MAX 72
#define _SC_SYNCHRONIZED_IO 73
#define _SC_THREAD_ATTR_STACKADDR 74
#define _SC_THREAD_ATTR_STACKSIZE 75
#define _SC_THREAD_CPUTIME 76
#define _SC_THREAD_DESTRUCTOR_ITERATIONS 77
#define _SC_THREAD_KEYS_MAX 78
#define _SC_THREAD_PRIO_INHERIT 79
#define _SC_THREAD_PRIO_PROTECT 80
#define _SC_THREAD_PRIORITY_SCHEDULING 81
#define _SC_THREAD_PROCESS_SHARED 82
#define _SC_THREAD_ROBUST_PRIO_INHERIT 83
#define _SC_THREAD_ROBUST_PRIO_PROTECT 84
#define _SC_THREAD_SAFE_FUNCTIONS 85
#define _SC_THREAD_SPORADIC_SERVER 86
#define _SC_THREAD_STACK_MIN 87
#define _SC_THREAD_THREADS_MAX 88
#define _SC_THREADS 89
#define _SC_TIMEOUTS 90
#define _SC_TIMER_MAX 91
#define _SC_TIMERS 92
#define _SC_TTY_NAME_MAX 93
#define _SC_TYPED_MEMORY_OBJECTS 94
#define _SC_TZNAME_MAX 95
#define _SC_V7_ILP32_OFF32 96
#define _SC_V7_ILP32_OFFBIG 97
#define _SC_V7_LP64_OFF64 98
#define _SC_V7_LPBIG_OFFBIG 99
#define _SC_V8_ILP32_OFF32 100
#define _SC_V8_ILP32_OFFBIG 101
#define _SC_V8_LP64_OFF64 102
#define _SC_V8_LPBIG_OFFBIG 103
#define _SC_VERSION 104
#define _SC_XOPEN_CRYPT 105
#define _SC_XOPEN_ENH_I18N 106
#define _SC_XOPEN_REALTIME 107
#define _SC_XOPEN_REALTIME_THREADS 108
#define _SC_XOPEN_SHM 109
#define _SC_XOPEN_UNIX 110
#define _SC_XOPEN_UUCP 111
#define _SC_XOPEN_VERSION 112
#define _SC_PAGE_SIZE _SC_PAGESIZE
#define _PC_2_SYMLINKS 1
#define _PC_ALLOC_SIZE_MIN 2
#define _PC_ASYNC_IO 3
#define _PC_CHOWN_RESTRICTED 4
#define _PC_FALLOC 5
#define _PC_FILESIZEBITS 6
#define _PC_LINK_MAX 7
#define _PC_MAX_CANON 8
#define _PC_MAX_INPUT 9
#define _PC_NAME_MAX 10
#define _PC_NO_TRUNC 11
#define _PC_PATH_MAX 12
#define _PC_PIPE_BUF 13
#define _PC_PRIO_IO 14
#define _PC_REC_INCR_XFER_SIZE 15
#define _PC_REC_MAX_XFER_SIZE 16
#define _PC_REC_MIN_XFER_SIZE 17
#define _PC_REC_XFER_ALIGN 18
#define _PC_SYMLINK_MAX 19
#define _PC_SYNC_IO 20
#define _PC_TEXTDOMAIN_MAX 21
#define _PC_TIMESTAMP_RESOLUTION 22
#define _PC_VDISABLE 23
#define _CS_PATH 1
#define _CS_POSIX_V8_WIDTH_RESTRICTED_ENVS 2
#define _CS_V8_ENV 3
#define _CS_POSIX_V7_WIDTH_RESTRICTED_ENVS 4
#define _CS_V7_ENV 5
#define _CS_POSIX_V8_ILP32_OFF32_CFLAGS 6
#define _CS_POSIX_V8_ILP32_OFF32_LDFLAGS 7
#define _CS_POSIX_V8_ILP32_OFF32_LIBS 8
#define _CS_POSIX_V8_ILP32_OFFBIG_CFLAGS 9
#define _CS_POSIX_V8_ILP32_OFFBIG_LDFLAGS 10
#define _CS_POSIX_V8_ILP32_OFFBIG_LIBS 11
#define _CS_POSIX_V8_LP64_OFF64_CFLAGS 12
#define _CS_POSIX_V8_LP64_OFF64_LDFLAGS 13
#define _CS_POSIX_V8_LP64_OFF64_LIBS 14
#define _CS_POSIX_V8_LPBIG_OFFBIG_CFLAGS 15
#define _CS_POSIX_V8_LPBIG_OFFBIG_LDFLAGS 16
#define _CS_POSIX_V8_LPBIG_OFFBIG_LIBS 17
#define _CS_POSIX_V7_ILP32_OFF32_CFLAGS 18
#define _CS_POSIX_V7_ILP32_OFF32_LDFLAGS 19
#define _CS_POSIX_V7_ILP32_OFF32_LIBS 20
#define _CS_POSIX_V7_ILP32_OFFBIG_CFLAGS 21
#define _CS_POSIX_V7_ILP32_OFFBIG_LDFLAGS 22
#define _CS_POSIX_V7_ILP32_OFFBIG_LIBS 23
#define _CS_POSIX_V7_LP64_OFF64_CFLAGS 24
#define _CS_POSIX_V7_LP64_OFF64_LDFLAGS 25
#define _CS_POSIX_V7_LP64_OFF64_LIBS 26
#define _CS_POSIX_V7_LPBIG_OFFBIG_CFLAGS 27
#define _CS_POSIX_V7_LPBIG_OFFBIG_LDFLAGS 28
#define _CS_POSIX_V7_LPBIG_OFFBIG_LIBS 29
#define _CS_POSIX_V8_THREADS_CFLAGS 30
#define _CS_POSIX_V8_THREADS_LDFLAGS 31
#define _CS_POSIX_V7_THREADS_CFLAGS 32
#define _CS_POSIX_V7_THREADS_LDFLAGS 33
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr SEEK_DATA
#pragma tcc yasc_constexpr SEEK_HOLE
#pragma tcc yasc_constexpr STDIN_FILENO
#pragma tcc yasc_constexpr STDOUT_FILENO
#pragma tcc yasc_constexpr STDERR_FILENO
#pragma tcc yasc_constexpr F_ULOCK
#pragma tcc yasc_constexpr F_LOCK
#pragma tcc yasc_constexpr F_TLOCK
#pragma tcc yasc_constexpr F_TEST
#pragma tcc yasc_constexpr POSIX_CLOSE_RESTART
#pragma tcc yasc_constexpr O_CLOFORK
#pragma tcc yasc_constexpr O_CLOEXEC
#pragma tcc yasc_constexpr SEEK_SET
#pragma tcc yasc_constexpr SEEK_CUR
#pragma tcc yasc_constexpr SEEK_END
#pragma tcc yasc_constexpr R_OK
#pragma tcc yasc_constexpr W_OK
#pragma tcc yasc_constexpr X_OK
#pragma tcc yasc_constexpr F_OK
#pragma tcc yasc_constexpr _POSIX_VERSION
#pragma tcc yasc_constexpr _POSIX2_VERSION
#pragma tcc yasc_constexpr _XOPEN_VERSION
#pragma tcc yasc_constexpr _POSIX_ADVISORY_INFO
#pragma tcc yasc_constexpr _POSIX_ASYNCHRONOUS_IO
#pragma tcc yasc_constexpr _POSIX_BARRIERS
#pragma tcc yasc_constexpr _POSIX_CHOWN_RESTRICTED
#pragma tcc yasc_constexpr _POSIX_CLOCK_SELECTION
#pragma tcc yasc_constexpr _POSIX_CPUTIME
#pragma tcc yasc_constexpr _POSIX_DEVICE_CONTROL
#pragma tcc yasc_constexpr _POSIX_FSYNC
#pragma tcc yasc_constexpr _POSIX_IPV6
#pragma tcc yasc_constexpr _POSIX_JOB_CONTROL
#pragma tcc yasc_constexpr _POSIX_MAPPED_FILES
#pragma tcc yasc_constexpr _POSIX_MEMLOCK
#pragma tcc yasc_constexpr _POSIX_MEMLOCK_RANGE
#pragma tcc yasc_constexpr _POSIX_MEMORY_PROTECTION
#pragma tcc yasc_constexpr _POSIX_MESSAGE_PASSING
#pragma tcc yasc_constexpr _POSIX_MONOTONIC_CLOCK
#pragma tcc yasc_constexpr _POSIX_NO_TRUNC
#pragma tcc yasc_constexpr _POSIX_PRIORITIZED_IO
#pragma tcc yasc_constexpr _POSIX_PRIORITY_SCHEDULING
#pragma tcc yasc_constexpr _POSIX_RAW_SOCKETS
#pragma tcc yasc_constexpr _POSIX_READER_WRITER_LOCKS
#pragma tcc yasc_constexpr _POSIX_REALTIME_SIGNALS
#pragma tcc yasc_constexpr _POSIX_REGEXP
#pragma tcc yasc_constexpr _POSIX_SAVED_IDS
#pragma tcc yasc_constexpr _POSIX_SEMAPHORES
#pragma tcc yasc_constexpr _POSIX_SHARED_MEMORY_OBJECTS
#pragma tcc yasc_constexpr _POSIX_SHELL
#pragma tcc yasc_constexpr _POSIX_SPAWN
#pragma tcc yasc_constexpr _POSIX_SPIN_LOCKS
#pragma tcc yasc_constexpr _POSIX_SPORADIC_SERVER
#pragma tcc yasc_constexpr _POSIX_SYNCHRONIZED_IO
#pragma tcc yasc_constexpr _POSIX_THREAD_ATTR_STACKADDR
#pragma tcc yasc_constexpr _POSIX_THREAD_ATTR_STACKSIZE
#pragma tcc yasc_constexpr _POSIX_THREAD_CPUTIME
#pragma tcc yasc_constexpr _POSIX_THREAD_PRIO_INHERIT
#pragma tcc yasc_constexpr _POSIX_THREAD_PRIO_PROTECT
#pragma tcc yasc_constexpr _POSIX_THREAD_PRIORITY_SCHEDULING
#pragma tcc yasc_constexpr _POSIX_THREAD_PROCESS_SHARED
#pragma tcc yasc_constexpr _POSIX_THREAD_ROBUST_PRIO_INHERIT
#pragma tcc yasc_constexpr _POSIX_THREAD_ROBUST_PRIO_PROTECT
#pragma tcc yasc_constexpr _POSIX_THREAD_SAFE_FUNCTIONS
#pragma tcc yasc_constexpr _POSIX_THREAD_SPORADIC_SERVER
#pragma tcc yasc_constexpr _POSIX_THREADS
#pragma tcc yasc_constexpr _POSIX_TIMEOUTS
#pragma tcc yasc_constexpr _POSIX_TIMERS
#pragma tcc yasc_constexpr _POSIX_TYPED_MEMORY_OBJECTS
#pragma tcc yasc_constexpr _POSIX_V7_ILP32_OFF32
#pragma tcc yasc_constexpr _POSIX_V7_ILP32_OFFBIG
#pragma tcc yasc_constexpr _POSIX_V7_LP64_OFF64
#pragma tcc yasc_constexpr _POSIX_V7_LPBIG_OFFBIG
#pragma tcc yasc_constexpr _POSIX_V8_ILP32_OFF32
#pragma tcc yasc_constexpr _POSIX_V8_ILP32_OFFBIG
#pragma tcc yasc_constexpr _POSIX_V8_LP64_OFF64
#pragma tcc yasc_constexpr _POSIX_V8_LPBIG_OFFBIG
#pragma tcc yasc_constexpr _POSIX2_C_BIND
#pragma tcc yasc_constexpr _POSIX2_C_DEV
#pragma tcc yasc_constexpr _POSIX2_CHAR_TERM
#pragma tcc yasc_constexpr _POSIX2_FORT_RUN
#pragma tcc yasc_constexpr _POSIX2_LOCALEDEF
#pragma tcc yasc_constexpr _POSIX2_SW_DEV
#pragma tcc yasc_constexpr _POSIX2_UPE
#pragma tcc yasc_constexpr _POSIX2_SYMLINKS
#pragma tcc yasc_constexpr _XOPEN_CRYPT
#pragma tcc yasc_constexpr _XOPEN_ENH_I18N
#pragma tcc yasc_constexpr _XOPEN_REALTIME
#pragma tcc yasc_constexpr _XOPEN_REALTIME_THREADS
#pragma tcc yasc_constexpr _XOPEN_SHM
#pragma tcc yasc_constexpr _XOPEN_UNIX
#pragma tcc yasc_constexpr _XOPEN_UUCP
#pragma tcc yasc_constexpr _POSIX_ASYNC_IO
#pragma tcc yasc_constexpr _POSIX_FALLOC
#pragma tcc yasc_constexpr _POSIX_PRIO_IO
#pragma tcc yasc_constexpr _POSIX_SYNC_IO
#pragma tcc yasc_constexpr _POSIX_TIMESTAMP_RESOLUTION
#pragma tcc yasc_constexpr _POSIX_VDISABLE
#pragma tcc yasc_constexpr _SC_ARG_MAX
#pragma tcc yasc_constexpr _SC_PAGESIZE
#pragma tcc yasc_constexpr _SC_CLK_TCK
#pragma tcc yasc_constexpr _SC_NPROCESSORS_CONF
#pragma tcc yasc_constexpr _SC_NGROUPS_MAX
#pragma tcc yasc_constexpr _SC_2_C_BIND
#pragma tcc yasc_constexpr _SC_2_C_DEV
#pragma tcc yasc_constexpr _SC_2_CHAR_TERM
#pragma tcc yasc_constexpr _SC_2_FORT_RUN
#pragma tcc yasc_constexpr _SC_2_LOCALEDEF
#pragma tcc yasc_constexpr _SC_2_SW_DEV
#pragma tcc yasc_constexpr _SC_2_UPE
#pragma tcc yasc_constexpr _SC_2_VERSION
#pragma tcc yasc_constexpr _SC_ADVISORY_INFO
#pragma tcc yasc_constexpr _SC_AIO_LISTIO_MAX
#pragma tcc yasc_constexpr _SC_AIO_MAX
#pragma tcc yasc_constexpr _SC_AIO_PRIO_DELTA_MAX
#pragma tcc yasc_constexpr _SC_ASYNCHRONOUS_IO
#pragma tcc yasc_constexpr _SC_ATEXIT_MAX
#pragma tcc yasc_constexpr _SC_BARRIERS
#pragma tcc yasc_constexpr _SC_BC_BASE_MAX
#pragma tcc yasc_constexpr _SC_BC_DIM_MAX
#pragma tcc yasc_constexpr _SC_BC_SCALE_MAX
#pragma tcc yasc_constexpr _SC_BC_STRING_MAX
#pragma tcc yasc_constexpr _SC_CHILD_MAX
#pragma tcc yasc_constexpr _SC_CLOCK_SELECTION
#pragma tcc yasc_constexpr _SC_COLL_WEIGHTS_MAX
#pragma tcc yasc_constexpr _SC_CPUTIME
#pragma tcc yasc_constexpr _SC_DELAYTIMER_MAX
#pragma tcc yasc_constexpr _SC_DEVICE_CONTROL
#pragma tcc yasc_constexpr _SC_EXPR_NEST_MAX
#pragma tcc yasc_constexpr _SC_FSYNC
#pragma tcc yasc_constexpr _SC_GETGR_R_SIZE_MAX
#pragma tcc yasc_constexpr _SC_GETPW_R_SIZE_MAX
#pragma tcc yasc_constexpr _SC_HOST_NAME_MAX
#pragma tcc yasc_constexpr _SC_IOV_MAX
#pragma tcc yasc_constexpr _SC_IPV6
#pragma tcc yasc_constexpr _SC_JOB_CONTROL
#pragma tcc yasc_constexpr _SC_LINE_MAX
#pragma tcc yasc_constexpr _SC_LOGIN_NAME_MAX
#pragma tcc yasc_constexpr _SC_MAPPED_FILES
#pragma tcc yasc_constexpr _SC_MEMLOCK
#pragma tcc yasc_constexpr _SC_MEMLOCK_RANGE
#pragma tcc yasc_constexpr _SC_MEMORY_PROTECTION
#pragma tcc yasc_constexpr _SC_MESSAGE_PASSING
#pragma tcc yasc_constexpr _SC_MONOTONIC_CLOCK
#pragma tcc yasc_constexpr _SC_MQ_OPEN_MAX
#pragma tcc yasc_constexpr _SC_MQ_PRIO_MAX
#pragma tcc yasc_constexpr _SC_NPROCESSORS_ONLN
#pragma tcc yasc_constexpr _SC_NSIG
#pragma tcc yasc_constexpr _SC_OPEN_MAX
#pragma tcc yasc_constexpr _SC_PRIORITIZED_IO
#pragma tcc yasc_constexpr _SC_PRIORITY_SCHEDULING
#pragma tcc yasc_constexpr _SC_RAW_SOCKETS
#pragma tcc yasc_constexpr _SC_RE_DUP_MAX
#pragma tcc yasc_constexpr _SC_READER_WRITER_LOCKS
#pragma tcc yasc_constexpr _SC_REALTIME_SIGNALS
#pragma tcc yasc_constexpr _SC_REGEXP
#pragma tcc yasc_constexpr _SC_RTSIG_MAX
#pragma tcc yasc_constexpr _SC_SAVED_IDS
#pragma tcc yasc_constexpr _SC_SEM_NSEMS_MAX
#pragma tcc yasc_constexpr _SC_SEM_VALUE_MAX
#pragma tcc yasc_constexpr _SC_SEMAPHORES
#pragma tcc yasc_constexpr _SC_SHARED_MEMORY_OBJECTS
#pragma tcc yasc_constexpr _SC_SHELL
#pragma tcc yasc_constexpr _SC_SIGQUEUE_MAX
#pragma tcc yasc_constexpr _SC_SPAWN
#pragma tcc yasc_constexpr _SC_SPIN_LOCKS
#pragma tcc yasc_constexpr _SC_SPORADIC_SERVER
#pragma tcc yasc_constexpr _SC_SS_REPL_MAX
#pragma tcc yasc_constexpr _SC_STREAM_MAX
#pragma tcc yasc_constexpr _SC_SYMLOOP_MAX
#pragma tcc yasc_constexpr _SC_SYNCHRONIZED_IO
#pragma tcc yasc_constexpr _SC_THREAD_ATTR_STACKADDR
#pragma tcc yasc_constexpr _SC_THREAD_ATTR_STACKSIZE
#pragma tcc yasc_constexpr _SC_THREAD_CPUTIME
#pragma tcc yasc_constexpr _SC_THREAD_DESTRUCTOR_ITERATIONS
#pragma tcc yasc_constexpr _SC_THREAD_KEYS_MAX
#pragma tcc yasc_constexpr _SC_THREAD_PRIO_INHERIT
#pragma tcc yasc_constexpr _SC_THREAD_PRIO_PROTECT
#pragma tcc yasc_constexpr _SC_THREAD_PRIORITY_SCHEDULING
#pragma tcc yasc_constexpr _SC_THREAD_PROCESS_SHARED
#pragma tcc yasc_constexpr _SC_THREAD_ROBUST_PRIO_INHERIT
#pragma tcc yasc_constexpr _SC_THREAD_ROBUST_PRIO_PROTECT
#pragma tcc yasc_constexpr _SC_THREAD_SAFE_FUNCTIONS
#pragma tcc yasc_constexpr _SC_THREAD_SPORADIC_SERVER
#pragma tcc yasc_constexpr _SC_THREAD_STACK_MIN
#pragma tcc yasc_constexpr _SC_THREAD_THREADS_MAX
#pragma tcc yasc_constexpr _SC_THREADS
#pragma tcc yasc_constexpr _SC_TIMEOUTS
#pragma tcc yasc_constexpr _SC_TIMER_MAX
#pragma tcc yasc_constexpr _SC_TIMERS
#pragma tcc yasc_constexpr _SC_TTY_NAME_MAX
#pragma tcc yasc_constexpr _SC_TYPED_MEMORY_OBJECTS
#pragma tcc yasc_constexpr _SC_TZNAME_MAX
#pragma tcc yasc_constexpr _SC_V7_ILP32_OFF32
#pragma tcc yasc_constexpr _SC_V7_ILP32_OFFBIG
#pragma tcc yasc_constexpr _SC_V7_LP64_OFF64
#pragma tcc yasc_constexpr _SC_V7_LPBIG_OFFBIG
#pragma tcc yasc_constexpr _SC_V8_ILP32_OFF32
#pragma tcc yasc_constexpr _SC_V8_ILP32_OFFBIG
#pragma tcc yasc_constexpr _SC_V8_LP64_OFF64
#pragma tcc yasc_constexpr _SC_V8_LPBIG_OFFBIG
#pragma tcc yasc_constexpr _SC_VERSION
#pragma tcc yasc_constexpr _SC_XOPEN_CRYPT
#pragma tcc yasc_constexpr _SC_XOPEN_ENH_I18N
#pragma tcc yasc_constexpr _SC_XOPEN_REALTIME
#pragma tcc yasc_constexpr _SC_XOPEN_REALTIME_THREADS
#pragma tcc yasc_constexpr _SC_XOPEN_SHM
#pragma tcc yasc_constexpr _SC_XOPEN_UNIX
#pragma tcc yasc_constexpr _SC_XOPEN_UUCP
#pragma tcc yasc_constexpr _SC_XOPEN_VERSION
#pragma tcc yasc_constexpr _SC_PAGE_SIZE
#pragma tcc yasc_constexpr _PC_2_SYMLINKS
#pragma tcc yasc_constexpr _PC_ALLOC_SIZE_MIN
#pragma tcc yasc_constexpr _PC_ASYNC_IO
#pragma tcc yasc_constexpr _PC_CHOWN_RESTRICTED
#pragma tcc yasc_constexpr _PC_FALLOC
#pragma tcc yasc_constexpr _PC_FILESIZEBITS
#pragma tcc yasc_constexpr _PC_LINK_MAX
#pragma tcc yasc_constexpr _PC_MAX_CANON
#pragma tcc yasc_constexpr _PC_MAX_INPUT
#pragma tcc yasc_constexpr _PC_NAME_MAX
#pragma tcc yasc_constexpr _PC_NO_TRUNC
#pragma tcc yasc_constexpr _PC_PATH_MAX
#pragma tcc yasc_constexpr _PC_PIPE_BUF
#pragma tcc yasc_constexpr _PC_PRIO_IO
#pragma tcc yasc_constexpr _PC_REC_INCR_XFER_SIZE
#pragma tcc yasc_constexpr _PC_REC_MAX_XFER_SIZE
#pragma tcc yasc_constexpr _PC_REC_MIN_XFER_SIZE
#pragma tcc yasc_constexpr _PC_REC_XFER_ALIGN
#pragma tcc yasc_constexpr _PC_SYMLINK_MAX
#pragma tcc yasc_constexpr _PC_SYNC_IO
#pragma tcc yasc_constexpr _PC_TEXTDOMAIN_MAX
#pragma tcc yasc_constexpr _PC_TIMESTAMP_RESOLUTION
#pragma tcc yasc_constexpr _PC_VDISABLE
#pragma tcc yasc_constexpr _CS_PATH
#pragma tcc yasc_constexpr _CS_POSIX_V8_WIDTH_RESTRICTED_ENVS
#pragma tcc yasc_constexpr _CS_V8_ENV
#pragma tcc yasc_constexpr _CS_POSIX_V7_WIDTH_RESTRICTED_ENVS
#pragma tcc yasc_constexpr _CS_V7_ENV
#pragma tcc yasc_constexpr _CS_POSIX_V8_ILP32_OFF32_CFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V8_ILP32_OFF32_LDFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V8_ILP32_OFF32_LIBS
#pragma tcc yasc_constexpr _CS_POSIX_V8_ILP32_OFFBIG_CFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V8_ILP32_OFFBIG_LDFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V8_ILP32_OFFBIG_LIBS
#pragma tcc yasc_constexpr _CS_POSIX_V8_LP64_OFF64_CFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V8_LP64_OFF64_LDFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V8_LP64_OFF64_LIBS
#pragma tcc yasc_constexpr _CS_POSIX_V8_LPBIG_OFFBIG_CFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V8_LPBIG_OFFBIG_LDFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V8_LPBIG_OFFBIG_LIBS
#pragma tcc yasc_constexpr _CS_POSIX_V7_ILP32_OFF32_CFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V7_ILP32_OFF32_LDFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V7_ILP32_OFF32_LIBS
#pragma tcc yasc_constexpr _CS_POSIX_V7_ILP32_OFFBIG_CFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V7_ILP32_OFFBIG_LDFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V7_ILP32_OFFBIG_LIBS
#pragma tcc yasc_constexpr _CS_POSIX_V7_LP64_OFF64_CFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V7_LP64_OFF64_LDFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V7_LP64_OFF64_LIBS
#pragma tcc yasc_constexpr _CS_POSIX_V7_LPBIG_OFFBIG_CFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V7_LPBIG_OFFBIG_LDFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V7_LPBIG_OFFBIG_LIBS
#pragma tcc yasc_constexpr _CS_POSIX_V8_THREADS_CFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V8_THREADS_LDFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V7_THREADS_CFLAGS
#pragma tcc yasc_constexpr _CS_POSIX_V7_THREADS_LDFLAGS
#endif
#endif

#ifdef __YASC__
#pragma yasc import unistd
#else
typedef unsigned int uint32_t;
#if __x86_64__
typedef long intptr_t;
#else
typedef int intptr_t;
#endif
typedef uint16_t gid_t;
typedef uint16_t uid_t;
typedef intptr_t ssize_t;
typedef int32_t pid_t;
typedef signed long off_t;
typedef long long off64_t;
typedef __SIZE_TYPE__ size_t;
int close(int fd);
ssize_t read(int fd, void * buf, size_t n);
ssize_t write(int fd, void const * buf, size_t n);
off_t lseek(int fd, off_t offset, int whence);
off64_t lseek64(int fd, off64_t offset, int whence);
ssize_t pread(int fd, void * buf, size_t n, off_t offset);
ssize_t pwrite(int fd, void const * buf, size_t n, off_t offset);
int pipe(int fds[2]) __attribute__((__nonnull__(1)));
int pipe2(int fds[2], int flags) __attribute__((__nonnull__(1)));
int dup(int fd);
int dup2(int fd, int fd2);
int dup3(int fd, int fd2, int flags);
int posix_close(int fd, int flag);
int ftruncate(int fd, off_t length);
__yasc_unimplemented("no record locks") int lockf(int fd, int cmd, off_t len);
int access(char const * name, int mode) __attribute__((__nonnull__(1)));
char * getcwd(char buf[], size_t size);
int chdir(char const * path) __attribute__((__nonnull__(1)));
int fchdir(int fd);
int fsync(int fd);
int fdatasync(int fd);
int faccessat(int dirfd, char const * pathname, int mode, int flags) __attribute__((__nonnull__(2)));
int truncate(char const * path, off_t length) __attribute__((__nonnull__(1)));
int link(char const * oldpath, char const * newpath) __attribute__((__nonnull__(1, 2)));
int linkat(int olddirfd, char const * oldpath, int newdirfd, char const * newpath, int flags) __attribute__((__nonnull__(2, 4)));
int symlink(char const * target, char const * linkpath) __attribute__((__nonnull__(1, 2)));
int symlinkat(char const * target, int newdirfd, char const * linkpath) __attribute__((__nonnull__(1, 3)));
ssize_t readlink(char const * pathname, char buf[], size_t bufsiz) __attribute__((__nonnull__(1, 2)));
ssize_t readlinkat(int dirfd, char const * pathname, char buf[], size_t bufsiz) __attribute__((__nonnull__(2, 3)));
int unlink(char const * pathname) __attribute__((__nonnull__(1)));
int unlinkat(int dirfd, char const * pathname, int flags) __attribute__((__nonnull__(2)));
int rmdir(char const * pathname) __attribute__((__nonnull__(1)));
int chown(char const * path, uid_t owner, gid_t group) __attribute__((__nonnull__(1)));
int fchown(int fd, uid_t owner, gid_t group);
int lchown(char const * path, uid_t owner, gid_t group) __attribute__((__nonnull__(1)));
int fchownat(int dirfd, char const * pathname, uid_t owner, gid_t group, int flags);
void sync(void);
__yasc_unimplemented("no change of root directory") int chroot(char const * path) __attribute__((__nonnull__(1)));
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
uid_t getuid(void);
uid_t geteuid(void);
gid_t getgid(void);
gid_t getegid(void);
int getresuid(uid_t * ruid, uid_t * euid, uid_t * suid) __attribute__((__nonnull__(1, 2, 3)));
int getresgid(gid_t * rgid, gid_t * egid, gid_t * sgid) __attribute__((__nonnull__(1, 2, 3)));
int setuid(uid_t uid);
int seteuid(uid_t uid);
int setgid(gid_t gid);
int setegid(gid_t gid);
__yasc_unimplemented("the kernel keeps no saved ids") int setreuid(uid_t ruid, uid_t euid);
__yasc_unimplemented("the kernel keeps no saved ids") int setregid(gid_t rgid, gid_t egid);
__yasc_unimplemented("the kernel keeps no saved ids") int setresuid(uid_t ruid, uid_t euid, uid_t suid);
__yasc_unimplemented("the kernel keeps no saved ids") int setresgid(gid_t rgid, gid_t egid, gid_t sgid);
int getgroups(int size, gid_t * list);
char * getlogin(void);
int getlogin_r(char name[], size_t size) __attribute__((__nonnull__(1)));
int isatty(int fd);
__yasc_unimplemented("the kernel keeps no terminal names") char * ttyname(int fd);
__yasc_unimplemented("the kernel keeps no terminal names") int ttyname_r(int fd, char buf[], size_t size);
int gethostname(char name[], size_t size) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the host name is fixed") int sethostname(char const * name, size_t size) __attribute__((__nonnull__(1)));
__yasc_unimplemented("there is no host id") long gethostid(void);
__yasc_unimplemented("the kernel has no entropy source yet") int getentropy(void * buffer, size_t length);
void swab(void const * src, void * dest, ssize_t nbytes) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("there is no DES encryption") char * crypt(char const * key, char const * salt) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("there is no DES encryption") void encrypt(char block[64], int edflag) __attribute__((__nonnull__(1)));
long sysconf(int name);
long pathconf(char const * path, int name) __attribute__((__nonnull__(1)));
long fpathconf(int fd, int name);
size_t confstr(int name, char buf[], size_t len);
extern char * optarg;
extern int optind;
extern int opterr;
extern int optopt;
int getopt(int argc, char * const argv[], char const * optstring) __attribute__((__nonnull__(2, 3)));
#endif

#endif
