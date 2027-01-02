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

/* C header of yasc module sys.cdefs (cdefs.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_CDEFS_H
#define YASC_MODULE_SYS_CDEFS_H

#ifndef YASC_MODULE_SYS_CDEFS_BLOCKS

#define __CONCAT1(x, y) x##y
#define __CONCAT(x, y) __CONCAT1(x, y)
#define __STRING(x) #x
#define __XSTRING(x) __STRING(x)
#if __cplusplus
#define __BEGIN_DECLS extern "C" {
#define __END_DECLS }
#else
#define __BEGIN_DECLS 
#define __END_DECLS 
#endif
#if ! defined ( __THROW )
#define __THROW 
#endif
#define __aligned(x) __attribute__((__aligned__(x)))
#define __packed __attribute__((__packed__))
#define __section(x) __attribute__((__section__(x)))
#define __unused __attribute__((__unused__))
#define __used __attribute__((__used__))
#define __always_inline __inline__ __attribute__((__always_inline__))
#define __noinline __attribute__((__noinline__))
#define __dead2 __attribute__((__noreturn__))
#define __pure2 __attribute__((__const__))
#if __has_attribute ( __format__ )
#define __printflike(fmtarg, firstvararg) __attribute__((__format__(__printf__, fmtarg, firstvararg)))
#define __scanflike(fmtarg, firstvararg) __attribute__((__format__(__scanf__, fmtarg, firstvararg)))
#else
#define __printflike(fmtarg, firstvararg) 
#define __scanflike(fmtarg, firstvararg) 
#endif
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr __BEGIN_DECLS
#pragma tcc yasc_constexpr __END_DECLS
#pragma tcc yasc_constexpr __THROW
#pragma tcc yasc_constexpr __aligned
#pragma tcc yasc_constexpr __packed
#pragma tcc yasc_constexpr __section
#pragma tcc yasc_constexpr __unused
#pragma tcc yasc_constexpr __used
#pragma tcc yasc_constexpr __always_inline
#pragma tcc yasc_constexpr __noinline
#pragma tcc yasc_constexpr __dead2
#pragma tcc yasc_constexpr __pure2
#pragma tcc yasc_constexpr __printflike
#pragma tcc yasc_constexpr __scanflike
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.cdefs
#else
#define __predict_true(exp) ((__builtin_expect(!!((exp) + 0L), 1)) + 0L)
#define __predict_false(exp) ((__builtin_expect(!!((exp) + 0L), 0)) + 0L)
#endif

#endif
