/*
 Copyright (c) 2025 Mateusz Stadnik <matgla@live.com>

 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 SOFTWARE.
 */

/* C header of yasc module sys.perf (perf.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_PERF_H
#define YASC_MODULE_SYS_PERF_H

#ifdef __YASC__
#pragma yasc import sys.perf
#else
#ifndef __yasc_def_sys_perf_perf_syscall_entry
#define __yasc_def_sys_perf_perf_syscall_entry
typedef struct perf_syscall_entry {
  unsigned int syscall_id;
  unsigned int call_count;
  unsigned long long total_cycles;
  unsigned long long handler_cycles;
  unsigned int max_cycles;
  unsigned int bytes;
} perf_syscall_entry;
#endif
#ifndef __yasc_def_sys_perf_perf_dump_context
#define __yasc_def_sys_perf_perf_dump_context
typedef struct perf_dump_context {
  perf_syscall_entry * entries;
  int max_entries;
  int * num_entries;
  int reset;
  unsigned int cycles_per_us;
  unsigned int dropped;
  unsigned long long load_us;
} perf_dump_context;
#endif
int perf_dump(perf_syscall_entry * entries, int max_entries, int * num_entries, int reset);
int perf_dump_ctx(perf_dump_context * context) __attribute__((__nonnull__(1)));
void perf_dump_print(int reset);
void perf_dump_print_compact(int reset);
#endif

#endif
