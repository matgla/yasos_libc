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

/* C header of yasc module aio (aio.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_AIO_H
#define YASC_MODULE_AIO_H
#include <signal.h>
#include <sys/types.h>
#include <sys/_time.h>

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

#ifndef YASC_MODULE_AIO_BLOCKS

#define AIO_CANCELED 0
#define AIO_NOTCANCELED 1
#define AIO_ALLDONE 2
#define LIO_WAIT 0
#define LIO_NOWAIT 1
#define LIO_READ 0
#define LIO_WRITE 1
#define LIO_NOP 2
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr AIO_CANCELED
#pragma tcc yasc_constexpr AIO_NOTCANCELED
#pragma tcc yasc_constexpr AIO_ALLDONE
#pragma tcc yasc_constexpr LIO_WAIT
#pragma tcc yasc_constexpr LIO_NOWAIT
#pragma tcc yasc_constexpr LIO_READ
#pragma tcc yasc_constexpr LIO_WRITE
#pragma tcc yasc_constexpr LIO_NOP
#endif
#endif

#ifdef __YASC__
#pragma yasc import aio
#else
#ifndef __yasc_def_aio_aiocb
#define __yasc_def_aio_aiocb
struct aiocb {
  int aio_fildes;
  off_t aio_offset;
  volatile void * aio_buf;
  size_t aio_nbytes;
  int aio_reqprio;
  struct sigevent aio_sigevent;
  int aio_lio_opcode;
};
#endif
__yasc_unimplemented("the kernel has no asynchronous I/O") int aio_read(struct aiocb * aiocbp) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the kernel has no asynchronous I/O") int aio_write(struct aiocb * aiocbp) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the kernel has no asynchronous I/O") int aio_fsync(int op, struct aiocb * aiocbp) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the kernel has no asynchronous I/O") int lio_listio(int mode, struct aiocb * list[], int nent, struct sigevent const * sig) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the kernel has no asynchronous I/O") int aio_error(struct aiocb const * aiocbp) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the kernel has no asynchronous I/O") ssize_t aio_return(struct aiocb * aiocbp) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the kernel has no asynchronous I/O") int aio_suspend(struct aiocb * const list[], int nent, struct timespec const * timeout) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the kernel has no asynchronous I/O") int aio_cancel(int fildes, struct aiocb * aiocbp);
#endif

#endif
