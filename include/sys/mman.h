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
// SOFTWARE

/* C header of yasc module sys.mman (mman.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_MMAN_H
#define YASC_MODULE_SYS_MMAN_H
#include <stddef.h>

#ifndef YASC_MODULE_SYS_MMAN_BLOCKS

#define PROT_NONE 0x0
#define PROT_READ 0x1
#define PROT_WRITE 0x2
#define PROT_EXEC 0x4
#define MAP_SHARED 0x01
#define MAP_PRIVATE 0x02
#define MAP_FIXED 0x10
#define MAP_ANONYMOUS 0x20
#define MAP_GROWSDOWN 0x0100
#define MAP_DENYWRITE 0x0800
#define MAP_EXECUTABLE 0x1000
#define MAP_LOCKED 0x2000
#define MAP_NORESERVE 0x4000
#define MAP_POPULATE 0x8000
#define MAP_UNINITIALIZED 0x4000000
#define MAP_SLOW 0x100000
#define MAP_FAST 0x200000
#define MAP_TOP 0x400000
#define MAP_ANON MAP_ANONYMOUS
#define MAP_FILE 0
#define MAP_FAILED ((void *)-1)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr PROT_NONE
#pragma tcc yasc_constexpr PROT_READ
#pragma tcc yasc_constexpr PROT_WRITE
#pragma tcc yasc_constexpr PROT_EXEC
#pragma tcc yasc_constexpr MAP_SHARED
#pragma tcc yasc_constexpr MAP_PRIVATE
#pragma tcc yasc_constexpr MAP_FIXED
#pragma tcc yasc_constexpr MAP_ANONYMOUS
#pragma tcc yasc_constexpr MAP_GROWSDOWN
#pragma tcc yasc_constexpr MAP_DENYWRITE
#pragma tcc yasc_constexpr MAP_EXECUTABLE
#pragma tcc yasc_constexpr MAP_LOCKED
#pragma tcc yasc_constexpr MAP_NORESERVE
#pragma tcc yasc_constexpr MAP_POPULATE
#pragma tcc yasc_constexpr MAP_UNINITIALIZED
#pragma tcc yasc_constexpr MAP_SLOW
#pragma tcc yasc_constexpr MAP_FAST
#pragma tcc yasc_constexpr MAP_TOP
#pragma tcc yasc_constexpr MAP_ANON
#pragma tcc yasc_constexpr MAP_FILE
#pragma tcc yasc_constexpr MAP_FAILED
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.mman
#else
#ifndef __yasc_def_sys_mman_mmap_context
#define __yasc_def_sys_mman_mmap_context
typedef struct mmap_context {
  void * addr;
  int length;
  int prot;
  int flags;
  int fd;
  int offset;
  void * * result;
} mmap_context;
#endif
void * mmap(void * addr, int len, int prot, int flags, int fd, int offset);
int munmap(void * addr, int len);
void * mremap(void * addr, int old_len, int new_len, int flags);
int mprotect(void * addr, size_t len, int prot) __attribute__((__nonnull__(1)));
#endif

#endif
