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

/* sys._time: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module mqueue (mqueue.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_MQUEUE_H
#define YASC_MODULE_MQUEUE_H
#include <sys/types.h>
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

#ifndef YASC_MODULE_MQUEUE_BLOCKS

#define O_RDONLY 00000
#define O_WRONLY 00001
#define O_RDWR 00002
#define O_CREAT 00100
#define O_EXCL 00200
#define O_NONBLOCK 04000


#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr O_RDONLY
#pragma tcc yasc_constexpr O_WRONLY
#pragma tcc yasc_constexpr O_RDWR
#pragma tcc yasc_constexpr O_CREAT
#pragma tcc yasc_constexpr O_EXCL
#pragma tcc yasc_constexpr O_NONBLOCK
#endif
#endif

#ifdef __YASC__
#pragma yasc import mqueue
#else
typedef __SIZE_TYPE__ size_t;
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
typedef intptr_t ssize_t;
struct sigevent;
typedef int mqd_t;
#ifndef __yasc_def_mqueue_mq_attr
#define __yasc_def_mqueue_mq_attr
struct mq_attr {
  long mq_flags;
  long mq_maxmsg;
  long mq_msgsize;
  long mq_curmsgs;
};
#endif
__yasc_unimplemented("the kernel has no message queues") mqd_t mq_open(char const * name, int oflag, ...) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the kernel has no message queues") int mq_close(mqd_t mqdes);
__yasc_unimplemented("the kernel has no message queues") int mq_unlink(char const * name) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the kernel has no message queues") int mq_send(mqd_t mqdes, char const msg_ptr[], size_t msg_len, unsigned msg_prio) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the kernel has no message queues") int mq_timedsend(mqd_t mqdes, char const msg_ptr[], size_t msg_len, unsigned msg_prio, struct timespec const * abstime) __attribute__((__nonnull__(2, 5)));
__yasc_unimplemented("the kernel has no message queues") ssize_t mq_receive(mqd_t mqdes, char msg_ptr[], size_t msg_len, unsigned * msg_prio) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the kernel has no message queues") ssize_t mq_timedreceive(mqd_t mqdes, char msg_ptr[], size_t msg_len, unsigned * msg_prio, struct timespec const * abstime) __attribute__((__nonnull__(2, 5)));
__yasc_unimplemented("the kernel has no message queues") int mq_getattr(mqd_t mqdes, struct mq_attr * mqstat) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the kernel has no message queues") int mq_setattr(mqd_t mqdes, struct mq_attr const * mqstat, struct mq_attr * omqstat) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the kernel has no message queues") int mq_notify(mqd_t mqdes, struct sigevent const * notification);
#endif

#endif
