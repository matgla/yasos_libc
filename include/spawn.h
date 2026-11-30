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

/* sched: */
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

/* C header of yasc module spawn (spawn.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SPAWN_H
#define YASC_MODULE_SPAWN_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>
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


#define POSIX_SPAWN_RESETIDS 1
#define POSIX_SPAWN_SETPGROUP 2
#define POSIX_SPAWN_SETSCHEDPARAM 4
#define POSIX_SPAWN_SETSCHEDULER 8
#define POSIX_SPAWN_SETSIGDEF 16
#define POSIX_SPAWN_SETSIGMASK 32
#define POSIX_SPAWN_SETSID 128
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr POSIX_SPAWN_RESETIDS
#pragma tcc yasc_constexpr POSIX_SPAWN_SETPGROUP
#pragma tcc yasc_constexpr POSIX_SPAWN_SETSCHEDPARAM
#pragma tcc yasc_constexpr POSIX_SPAWN_SETSCHEDULER
#pragma tcc yasc_constexpr POSIX_SPAWN_SETSIGDEF
#pragma tcc yasc_constexpr POSIX_SPAWN_SETSIGMASK
#pragma tcc yasc_constexpr POSIX_SPAWN_SETSID
#endif

#ifdef __YASC__
#pragma yasc import spawn
#else
#ifndef __yasc_def_sched_sched_param
#define __yasc_def_sched_sched_param
struct sched_param {
  int sched_priority;
};
#endif
typedef uint16_t mode_t;
typedef int32_t pid_t;
#ifndef __yasc_def_sys_ucontext_sigset
#define __yasc_def_sys_ucontext_sigset
typedef struct sigset {
  unsigned long __bits[128 / sizeof(long)];
} sigset_t;
#endif
#ifndef __yasc_def_spawn_posix_spawnattr_t
#define __yasc_def_spawn_posix_spawnattr_t
typedef struct {
  short __flags;
  pid_t __pgroup;
  int __policy;
  struct sched_param __param;
  sigset_t __sigdefault;
  sigset_t __sigmask;
} posix_spawnattr_t;
#endif
#ifndef __yasc_def_spawn_posix_spawn_file_actions_t
#define __yasc_def_spawn_posix_spawn_file_actions_t
typedef struct {
  int __count;
  void * __actions;
} posix_spawn_file_actions_t;
#endif
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawn(pid_t * pid, char const * path, posix_spawn_file_actions_t const * file_actions, posix_spawnattr_t const * attrp, char * const argv[], char * const envp[]) __attribute__((__nonnull__(2, 5, 6)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnp(pid_t * pid, char const * file, posix_spawn_file_actions_t const * file_actions, posix_spawnattr_t const * attrp, char * const argv[], char * const envp[]) __attribute__((__nonnull__(2, 5, 6)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawn_file_actions_init(posix_spawn_file_actions_t * file_actions) __attribute__((__nonnull__(1)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawn_file_actions_destroy(posix_spawn_file_actions_t * file_actions) __attribute__((__nonnull__(1)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawn_file_actions_addopen(posix_spawn_file_actions_t * file_actions, int fildes, char const * path, int oflag, mode_t mode) __attribute__((__nonnull__(1, 3)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawn_file_actions_addclose(posix_spawn_file_actions_t * file_actions, int fildes) __attribute__((__nonnull__(1)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t * file_actions, int fildes, int newfildes) __attribute__((__nonnull__(1)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawn_file_actions_addchdir(posix_spawn_file_actions_t * file_actions, char const * path) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawn_file_actions_addfchdir(posix_spawn_file_actions_t * file_actions, int fildes) __attribute__((__nonnull__(1)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_init(posix_spawnattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_destroy(posix_spawnattr_t * attr) __attribute__((__nonnull__(1)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_getflags(posix_spawnattr_t const * attr, short * flags) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_setflags(posix_spawnattr_t * attr, short flags) __attribute__((__nonnull__(1)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_getpgroup(posix_spawnattr_t const * attr, pid_t * pgroup) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_setpgroup(posix_spawnattr_t * attr, pid_t pgroup) __attribute__((__nonnull__(1)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_getschedparam(posix_spawnattr_t const * attr, struct sched_param * schedparam) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_setschedparam(posix_spawnattr_t * attr, struct sched_param const * schedparam) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_getschedpolicy(posix_spawnattr_t const * attr, int * schedpolicy) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_setschedpolicy(posix_spawnattr_t * attr, int schedpolicy) __attribute__((__nonnull__(1)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_getsigdefault(posix_spawnattr_t const * attr, sigset_t * sigdefault) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_setsigdefault(posix_spawnattr_t * attr, sigset_t const * sigdefault) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_getsigmask(posix_spawnattr_t const * attr, sigset_t * sigmask) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("posix_spawn is not written yet: use vfork and exec") int posix_spawnattr_setsigmask(posix_spawnattr_t * attr, sigset_t const * sigmask) __attribute__((__nonnull__(1, 2)));
#endif

#endif
