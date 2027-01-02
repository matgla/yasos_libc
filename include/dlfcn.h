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

/* C header of yasc module dlfcn (dlfcn.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_DLFCN_H
#define YASC_MODULE_DLFCN_H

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

#ifndef YASC_MODULE_DLFCN_BLOCKS

#define RTLD_GLOBAL 0x00100
#define RTLD_LOCAL 0
#define RTLD_LAZY 0x00001
#define RTLD_NOW 0x00002
#define RTLD_DEFAULT ((void *)0)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr RTLD_GLOBAL
#pragma tcc yasc_constexpr RTLD_LOCAL
#pragma tcc yasc_constexpr RTLD_LAZY
#pragma tcc yasc_constexpr RTLD_NOW
#pragma tcc yasc_constexpr RTLD_DEFAULT
#endif
#endif

#ifdef __YASC__
#pragma yasc import dlfcn
#else
#ifndef __yasc_def_dlfcn_Dl_info_t
#define __yasc_def_dlfcn_Dl_info_t
typedef struct {
  char * dli_fname;
  void * dli_fbase;
  char * dli_sname;
  void * dli_saddr;
} Dl_info_t;
#endif
int dlclose(void * handle) __attribute__((__nonnull__(1)));
void * dlopen(char const * path, int mode);
void * dlsym(void const * handle, char const * name) __attribute__((__nonnull__(2)));
__yasc_unimplemented("no address lookup: dladdr has no symbol table to search") int dladdr(void const * addr, Dl_info_t * info);
char * dlerror(void);
#endif

#endif
