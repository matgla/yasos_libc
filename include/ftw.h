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

/* C header of yasc module ftw (ftw.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_FTW_H
#define YASC_MODULE_FTW_H
#include <sys/stat.h>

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

#define FTW_F 0
#define FTW_D 1
#define FTW_DNR 2
#define FTW_DP 3
#define FTW_NS 4
#define FTW_SL 5
#define FTW_SLN 6
#define FTW_PHYS 1
#define FTW_MOUNT 2
#define FTW_CHDIR 4
#define FTW_DEPTH 8
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr FTW_F
#pragma tcc yasc_constexpr FTW_D
#pragma tcc yasc_constexpr FTW_DNR
#pragma tcc yasc_constexpr FTW_DP
#pragma tcc yasc_constexpr FTW_NS
#pragma tcc yasc_constexpr FTW_SL
#pragma tcc yasc_constexpr FTW_SLN
#pragma tcc yasc_constexpr FTW_PHYS
#pragma tcc yasc_constexpr FTW_MOUNT
#pragma tcc yasc_constexpr FTW_CHDIR
#pragma tcc yasc_constexpr FTW_DEPTH
#endif

#ifdef __YASC__
#pragma yasc import ftw
#else
struct FTW {
  int base;
  int level;
};
__yasc_unimplemented("ftw is not written yet") int ftw(char const * path, int(* fn) (char const * path, struct stat const * sb, int typeflag), int fd_limit) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("nftw is not written yet") int nftw(char const * path, int(* fn) (char const * path, struct stat const * sb, int typeflag, struct FTW * ftwbuf), int fd_limit, int flags) __attribute__((__nonnull__(1, 2)));
#endif

#endif
