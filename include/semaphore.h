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

/* C header of yasc module semaphore (semaphore.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SEMAPHORE_H
#define YASC_MODULE_SEMAPHORE_H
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

#ifndef YASC_MODULE_SEMAPHORE_BLOCKS

#define O_CREAT 00100
#define O_EXCL 00200


#define SEM_FAILED ((sem_t *)0)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr O_CREAT
#pragma tcc yasc_constexpr O_EXCL
#pragma tcc yasc_constexpr SEM_FAILED
#endif
#endif

#ifdef __YASC__
#pragma yasc import semaphore
#else
#ifndef __yasc_def_sys__time_timespec
#define __yasc_def_sys__time_timespec
struct timespec {
  time_t tv_sec;
  long tv_nsec;
};
#endif
typedef int clockid_t;
#ifndef __yasc_def_semaphore_sem_t
#define __yasc_def_semaphore_sem_t
typedef struct {
  int value;
} sem_t;
#endif
int sem_init(sem_t * sem, int pshared, unsigned int value) __attribute__((__nonnull__(1)));
int sem_destroy(sem_t * sem) __attribute__((__nonnull__(1)));
__yasc_unimplemented("there are no named semaphores") sem_t * sem_open(char const * name, int oflag, ...) __attribute__((__nonnull__(1)));
__yasc_unimplemented("there are no named semaphores") int sem_close(sem_t * sem) __attribute__((__nonnull__(1)));
__yasc_unimplemented("there are no named semaphores") int sem_unlink(char const * name) __attribute__((__nonnull__(1)));
int sem_wait(sem_t * sem) __attribute__((__nonnull__(1)));
int sem_trywait(sem_t * sem) __attribute__((__nonnull__(1)));
__yasc_unimplemented("nothing can block here; use sem_trywait") int sem_timedwait(sem_t * sem, struct timespec const * abstime) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("nothing can block here; use sem_trywait") int sem_clockwait(sem_t * sem, clockid_t clock_id, struct timespec const * abstime) __attribute__((__nonnull__(1, 3)));
int sem_post(sem_t * sem) __attribute__((__nonnull__(1)));
__yasc_unimplemented("not written yet") int sem_getvalue(sem_t * sem, int * sval) __attribute__((__nonnull__(1, 2)));
#endif

#endif
