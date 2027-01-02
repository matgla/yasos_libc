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

/* C header of yasc module fnmatch (fnmatch.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_FNMATCH_H
#define YASC_MODULE_FNMATCH_H

#ifndef YASC_MODULE_FNMATCH_BLOCKS

#define FNM_PATHNAME (1 << 0)
#define FNM_NOESCAPE (1 << 1)
#define FNM_PERIOD (1 << 2)
#define FNM_LEADING_DIR (1 << 3)
#define FNM_CASEFOLD (1 << 4)
#define FNM_IGNORECASE FNM_CASEFOLD
#define FNM_FILE_NAME FNM_PATHNAME
#define FNM_NOMATCH 1
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr FNM_PATHNAME
#pragma tcc yasc_constexpr FNM_NOESCAPE
#pragma tcc yasc_constexpr FNM_PERIOD
#pragma tcc yasc_constexpr FNM_LEADING_DIR
#pragma tcc yasc_constexpr FNM_CASEFOLD
#pragma tcc yasc_constexpr FNM_IGNORECASE
#pragma tcc yasc_constexpr FNM_FILE_NAME
#pragma tcc yasc_constexpr FNM_NOMATCH
#endif
#endif

#ifdef __YASC__
#pragma yasc import fnmatch
#else
int fnmatch(char const * pattern, char const * string, int flags) __attribute__((__nonnull__(1, 2)));
#endif

#endif
