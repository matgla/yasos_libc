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

/* C header of yasc module glob (glob.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_GLOB_H
#define YASC_MODULE_GLOB_H
#include <stddef.h>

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

#ifndef YASC_MODULE_GLOB_BLOCKS

#define GLOB_ERR 0x01
#define GLOB_MARK 0x02
#define GLOB_NOSORT 0x04
#define GLOB_DOOFFS 0x08
#define GLOB_NOCHECK 0x10
#define GLOB_APPEND 0x20
#define GLOB_NOESCAPE 0x40
#define GLOB_NOSPACE 1
#define GLOB_ABORTED 2
#define GLOB_NOMATCH 3
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr GLOB_ERR
#pragma tcc yasc_constexpr GLOB_MARK
#pragma tcc yasc_constexpr GLOB_NOSORT
#pragma tcc yasc_constexpr GLOB_DOOFFS
#pragma tcc yasc_constexpr GLOB_NOCHECK
#pragma tcc yasc_constexpr GLOB_APPEND
#pragma tcc yasc_constexpr GLOB_NOESCAPE
#pragma tcc yasc_constexpr GLOB_NOSPACE
#pragma tcc yasc_constexpr GLOB_ABORTED
#pragma tcc yasc_constexpr GLOB_NOMATCH
#endif
#endif

#ifdef __YASC__
#pragma yasc import glob
#else
#ifndef __yasc_def_glob_glob_t
#define __yasc_def_glob_glob_t
typedef struct {
  size_t gl_pathc;
  char * * gl_pathv;
  size_t gl_offs;
} glob_t;
#endif
__yasc_unimplemented("glob is not written yet: use fnmatch") int glob(char const * pattern, int flags, int(* errfunc) (char const * epath, int eerrno), glob_t * pglob) __attribute__((__nonnull__(1, 4)));
__yasc_unimplemented("glob is not written yet: use fnmatch") void globfree(glob_t * pglob) __attribute__((__nonnull__(1)));
#endif

#endif
