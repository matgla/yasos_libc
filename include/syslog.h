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

/* C header of yasc module syslog (syslog.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYSLOG_H
#define YASC_MODULE_SYSLOG_H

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

#ifndef YASC_MODULE_SYSLOG_BLOCKS

#define LOG_PID 0x01
#define LOG_CONS 0x02
#define LOG_ODELAY 0x04
#define LOG_NDELAY 0x08
#define LOG_NOWAIT 0x10
#define LOG_KERN (0 << 3)
#define LOG_USER (1 << 3)
#define LOG_MAIL (2 << 3)
#define LOG_DAEMON (3 << 3)
#define LOG_AUTH (4 << 3)
#define LOG_LPR (6 << 3)
#define LOG_NEWS (7 << 3)
#define LOG_UUCP (8 << 3)
#define LOG_CRON (9 << 3)
#define LOG_LOCAL0 (16 << 3)
#define LOG_LOCAL1 (17 << 3)
#define LOG_LOCAL2 (18 << 3)
#define LOG_LOCAL3 (19 << 3)
#define LOG_LOCAL4 (20 << 3)
#define LOG_LOCAL5 (21 << 3)
#define LOG_LOCAL6 (22 << 3)
#define LOG_LOCAL7 (23 << 3)
#define LOG_EMERG 0
#define LOG_ALERT 1
#define LOG_CRIT 2
#define LOG_ERR 3
#define LOG_WARNING 4
#define LOG_NOTICE 5
#define LOG_INFO 6
#define LOG_DEBUG 7
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr LOG_PID
#pragma tcc yasc_constexpr LOG_CONS
#pragma tcc yasc_constexpr LOG_ODELAY
#pragma tcc yasc_constexpr LOG_NDELAY
#pragma tcc yasc_constexpr LOG_NOWAIT
#pragma tcc yasc_constexpr LOG_KERN
#pragma tcc yasc_constexpr LOG_USER
#pragma tcc yasc_constexpr LOG_MAIL
#pragma tcc yasc_constexpr LOG_DAEMON
#pragma tcc yasc_constexpr LOG_AUTH
#pragma tcc yasc_constexpr LOG_LPR
#pragma tcc yasc_constexpr LOG_NEWS
#pragma tcc yasc_constexpr LOG_UUCP
#pragma tcc yasc_constexpr LOG_CRON
#pragma tcc yasc_constexpr LOG_LOCAL0
#pragma tcc yasc_constexpr LOG_LOCAL1
#pragma tcc yasc_constexpr LOG_LOCAL2
#pragma tcc yasc_constexpr LOG_LOCAL3
#pragma tcc yasc_constexpr LOG_LOCAL4
#pragma tcc yasc_constexpr LOG_LOCAL5
#pragma tcc yasc_constexpr LOG_LOCAL6
#pragma tcc yasc_constexpr LOG_LOCAL7
#pragma tcc yasc_constexpr LOG_EMERG
#pragma tcc yasc_constexpr LOG_ALERT
#pragma tcc yasc_constexpr LOG_CRIT
#pragma tcc yasc_constexpr LOG_ERR
#pragma tcc yasc_constexpr LOG_WARNING
#pragma tcc yasc_constexpr LOG_NOTICE
#pragma tcc yasc_constexpr LOG_INFO
#pragma tcc yasc_constexpr LOG_DEBUG
#endif
#endif

#ifdef __YASC__
#pragma yasc import syslog
#else
#define LOG_MASK(pri) (1 << (pri))
#define LOG_UPTO(pri) ((1 << ((pri) + 1)) - 1)
__yasc_unimplemented("there is no system log to open") void openlog(char const * ident, int option, int facility);
__yasc_unimplemented("there is no system log to write to: write to a file") void syslog(int priority, char const * format, ...) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there is no system log connection to close") void closelog(void);
int setlogmask(int mask);
#endif

#endif
