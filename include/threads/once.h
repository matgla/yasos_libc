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

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module threads.once (once.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_THREADS_ONCE_H
#define YASC_MODULE_THREADS_ONCE_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

#ifndef YASC_MODULE_THREADS_ONCE_BLOCKS

#define ONCE_FLAG_INIT {0}
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr ONCE_FLAG_INIT
#endif
#endif

#ifdef __YASC__
#pragma yasc import threads.once
#else
#ifndef __yasc_def_sys_types_pthread_once
#define __yasc_def_sys_types_pthread_once
typedef struct pthread_once {
  int __done;
} pthread_once_t;
#endif
typedef pthread_once_t once_flag;
void call_once(once_flag * flag, void(* func) (void)) __attribute__((__nonnull__(1, 2)));
#endif

#endif
