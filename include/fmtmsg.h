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

/* C header of yasc module fmtmsg (fmtmsg.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_FMTMSG_H
#define YASC_MODULE_FMTMSG_H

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

#ifndef YASC_MODULE_FMTMSG_BLOCKS

#define MM_HARD 1l
#define MM_SOFT 2l
#define MM_FIRM 4l
#define MM_APPL 8l
#define MM_UTIL 16l
#define MM_OPSYS 32l
#define MM_RECOVER 64l
#define MM_NRECOV 128l
#define MM_PRINT 256l
#define MM_CONSOLE 512l
#define MM_NOSEV 0
#define MM_HALT 1
#define MM_ERROR 2
#define MM_WARNING 3
#define MM_INFO 4
#define MM_NULLLBL ((char *)0)
#define MM_NULLSEV 0
#define MM_NULLMC 0l
#define MM_NULLTXT ((char *)0)
#define MM_NULLACT ((char *)0)
#define MM_NULLTAG ((char *)0)
#define MM_OK 0
#define MM_NOTOK -1
#define MM_NOMSG 1
#define MM_NOCON 4
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr MM_HARD
#pragma tcc yasc_constexpr MM_SOFT
#pragma tcc yasc_constexpr MM_FIRM
#pragma tcc yasc_constexpr MM_APPL
#pragma tcc yasc_constexpr MM_UTIL
#pragma tcc yasc_constexpr MM_OPSYS
#pragma tcc yasc_constexpr MM_RECOVER
#pragma tcc yasc_constexpr MM_NRECOV
#pragma tcc yasc_constexpr MM_PRINT
#pragma tcc yasc_constexpr MM_CONSOLE
#pragma tcc yasc_constexpr MM_NOSEV
#pragma tcc yasc_constexpr MM_HALT
#pragma tcc yasc_constexpr MM_ERROR
#pragma tcc yasc_constexpr MM_WARNING
#pragma tcc yasc_constexpr MM_INFO
#pragma tcc yasc_constexpr MM_NULLLBL
#pragma tcc yasc_constexpr MM_NULLSEV
#pragma tcc yasc_constexpr MM_NULLMC
#pragma tcc yasc_constexpr MM_NULLTXT
#pragma tcc yasc_constexpr MM_NULLACT
#pragma tcc yasc_constexpr MM_NULLTAG
#pragma tcc yasc_constexpr MM_OK
#pragma tcc yasc_constexpr MM_NOTOK
#pragma tcc yasc_constexpr MM_NOMSG
#pragma tcc yasc_constexpr MM_NOCON
#endif
#endif

#ifdef __YASC__
#pragma yasc import fmtmsg
#else
__yasc_unimplemented("fmtmsg is not written yet: use fprintf") int fmtmsg(long classification, char const * label, int severity, char const * text, char const * action, char const * tag);
#endif

#endif
