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

/* C header of yasc module dlfcn (dlfcn.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_DLFCN_H
#define YASC_MODULE_DLFCN_H
#include <sys/_attrs.h>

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

#ifdef __YASC__
#pragma yasc import dlfcn
#else
int dlclose(void * handle) __attribute__((__nonnull__(1)));
void * dlopen(char const * path, int mode);
void * dlsym(void const * handle, char const * name) __attribute__((__nonnull__(2)));
char * dlerror(void);
#endif

#endif
