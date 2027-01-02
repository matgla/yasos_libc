// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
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

/* C header of yasc module errno (errno.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_ERRNO_H
#define YASC_MODULE_ERRNO_H

#ifndef YASC_MODULE_ERRNO_BLOCKS

#define EPERM 1
#define ENOENT 2
#define ESRCH 3
#define EINTR 4
#define EIO 5
#define ENXIO 6
#define E2BIG 7
#define ENOEXEC 8
#define EBADF 9
#define ECHILD 10
#define EAGAIN 11
#define ENOMEM 12
#define EACCES 13
#define EFAULT 14
#define ENOTBLK 15
#define EBUSY 16
#define EEXIST 17
#define EXDEV 18
#define ENODEV 19
#define ENOTDIR 20
#define EISDIR 21
#define EINVAL 22
#define ENFILE 23
#define EMFILE 24
#define ENOTTY 25
#define ETXTBSY 26
#define EFBIG 27
#define ENOSPC 28
#define ESPIPE 29
#define EROFS 30
#define EMLINK 31
#define EPIPE 32
#define EDOM 33
#define ERANGE 34
#define EDEADLK 35
#define EDEADLOCK EDEADLK
#define ENAMETOOLONG 36
#define ENOLCK 37
#define ENOSYS 38
#define ENOTEMPTY 39
#define ELOOP 40
#define EWOULDBLOCK EAGAIN
#define ENOMSG 42
#define EIDRM 43
#define ENOSTR 60
#define ENODATA 61
#define ETIME 62
#define ENOSR 63
#define ENOLINK 67
#define EPROTO 71
#define EMULTIHOP 72
#define EBADMSG 74
#define EOVERFLOW 75
#define EILSEQ 84
#define ENOTSOCK 88
#define EDESTADDRREQ 89
#define EMSGSIZE 90
#define EPROTOTYPE 91
#define ENOPROTOOPT 92
#define EPROTONOSUPPORT 93
#define ENOTSUP 95
#define EOPNOTSUPP ENOTSUP
#define EAFNOSUPPORT 97
#define EADDRINUSE 98
#define EADDRNOTAVAIL 99
#define ENETDOWN 100
#define ENETUNREACH 101
#define ENETRESET 102
#define ECONNABORTED 103
#define ECONNRESET 104
#define ENOBUFS 105
#define EISCONN 106
#define ENOTCONN 107
#define ETIMEDOUT 110
#define ECONNREFUSED 111
#define EHOSTDOWN 112
#define EHOSTUNREACH 113
#define EALREADY 114
#define EINPROGRESS 115
#define ESTALE 116
#define EDQUOT 122
#define ENOMEDIUM 123
#define EMEDIUMTYPE 124
#define ECANCELED 125
#define EOWNERDEAD 130
#define ENOTRECOVERABLE 131
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr EPERM
#pragma tcc yasc_constexpr ENOENT
#pragma tcc yasc_constexpr ESRCH
#pragma tcc yasc_constexpr EINTR
#pragma tcc yasc_constexpr EIO
#pragma tcc yasc_constexpr ENXIO
#pragma tcc yasc_constexpr E2BIG
#pragma tcc yasc_constexpr ENOEXEC
#pragma tcc yasc_constexpr EBADF
#pragma tcc yasc_constexpr ECHILD
#pragma tcc yasc_constexpr EAGAIN
#pragma tcc yasc_constexpr ENOMEM
#pragma tcc yasc_constexpr EACCES
#pragma tcc yasc_constexpr EFAULT
#pragma tcc yasc_constexpr ENOTBLK
#pragma tcc yasc_constexpr EBUSY
#pragma tcc yasc_constexpr EEXIST
#pragma tcc yasc_constexpr EXDEV
#pragma tcc yasc_constexpr ENODEV
#pragma tcc yasc_constexpr ENOTDIR
#pragma tcc yasc_constexpr EISDIR
#pragma tcc yasc_constexpr EINVAL
#pragma tcc yasc_constexpr ENFILE
#pragma tcc yasc_constexpr EMFILE
#pragma tcc yasc_constexpr ENOTTY
#pragma tcc yasc_constexpr ETXTBSY
#pragma tcc yasc_constexpr EFBIG
#pragma tcc yasc_constexpr ENOSPC
#pragma tcc yasc_constexpr ESPIPE
#pragma tcc yasc_constexpr EROFS
#pragma tcc yasc_constexpr EMLINK
#pragma tcc yasc_constexpr EPIPE
#pragma tcc yasc_constexpr EDOM
#pragma tcc yasc_constexpr ERANGE
#pragma tcc yasc_constexpr EDEADLK
#pragma tcc yasc_constexpr EDEADLOCK
#pragma tcc yasc_constexpr ENAMETOOLONG
#pragma tcc yasc_constexpr ENOLCK
#pragma tcc yasc_constexpr ENOSYS
#pragma tcc yasc_constexpr ENOTEMPTY
#pragma tcc yasc_constexpr ELOOP
#pragma tcc yasc_constexpr EWOULDBLOCK
#pragma tcc yasc_constexpr ENOMSG
#pragma tcc yasc_constexpr EIDRM
#pragma tcc yasc_constexpr ENOSTR
#pragma tcc yasc_constexpr ENODATA
#pragma tcc yasc_constexpr ETIME
#pragma tcc yasc_constexpr ENOSR
#pragma tcc yasc_constexpr ENOLINK
#pragma tcc yasc_constexpr EPROTO
#pragma tcc yasc_constexpr EMULTIHOP
#pragma tcc yasc_constexpr EBADMSG
#pragma tcc yasc_constexpr EOVERFLOW
#pragma tcc yasc_constexpr EILSEQ
#pragma tcc yasc_constexpr ENOTSOCK
#pragma tcc yasc_constexpr EDESTADDRREQ
#pragma tcc yasc_constexpr EMSGSIZE
#pragma tcc yasc_constexpr EPROTOTYPE
#pragma tcc yasc_constexpr ENOPROTOOPT
#pragma tcc yasc_constexpr EPROTONOSUPPORT
#pragma tcc yasc_constexpr ENOTSUP
#pragma tcc yasc_constexpr EOPNOTSUPP
#pragma tcc yasc_constexpr EAFNOSUPPORT
#pragma tcc yasc_constexpr EADDRINUSE
#pragma tcc yasc_constexpr EADDRNOTAVAIL
#pragma tcc yasc_constexpr ENETDOWN
#pragma tcc yasc_constexpr ENETUNREACH
#pragma tcc yasc_constexpr ENETRESET
#pragma tcc yasc_constexpr ECONNABORTED
#pragma tcc yasc_constexpr ECONNRESET
#pragma tcc yasc_constexpr ENOBUFS
#pragma tcc yasc_constexpr EISCONN
#pragma tcc yasc_constexpr ENOTCONN
#pragma tcc yasc_constexpr ETIMEDOUT
#pragma tcc yasc_constexpr ECONNREFUSED
#pragma tcc yasc_constexpr EHOSTDOWN
#pragma tcc yasc_constexpr EHOSTUNREACH
#pragma tcc yasc_constexpr EALREADY
#pragma tcc yasc_constexpr EINPROGRESS
#pragma tcc yasc_constexpr ESTALE
#pragma tcc yasc_constexpr EDQUOT
#pragma tcc yasc_constexpr ENOMEDIUM
#pragma tcc yasc_constexpr EMEDIUMTYPE
#pragma tcc yasc_constexpr ECANCELED
#pragma tcc yasc_constexpr EOWNERDEAD
#pragma tcc yasc_constexpr ENOTRECOVERABLE
#endif
#endif

#ifdef __YASC__
#pragma yasc import errno
#else
extern int errno;
#endif

#endif
