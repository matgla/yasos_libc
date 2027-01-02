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

/* C header of yasc module tar (tar.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_TAR_H
#define YASC_MODULE_TAR_H

#ifndef YASC_MODULE_TAR_BLOCKS

#define TMAGIC "ustar"
#define TMAGLEN 6
#define TVERSION "00"
#define TVERSLEN 2
#define REGTYPE '0'
#define AREGTYPE '\0'
#define LNKTYPE '1'
#define SYMTYPE '2'
#define CHRTYPE '3'
#define BLKTYPE '4'
#define DIRTYPE '5'
#define FIFOTYPE '6'
#define CONTTYPE '7'
#define TSUID 04000
#define TSGID 02000
#define TSVTX 01000
#define TUREAD 00400
#define TUWRITE 00200
#define TUEXEC 00100
#define TGREAD 00040
#define TGWRITE 00020
#define TGEXEC 00010
#define TOREAD 00004
#define TOWRITE 00002
#define TOEXEC 00001
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr TMAGIC
#pragma tcc yasc_constexpr TMAGLEN
#pragma tcc yasc_constexpr TVERSION
#pragma tcc yasc_constexpr TVERSLEN
#pragma tcc yasc_constexpr REGTYPE
#pragma tcc yasc_constexpr AREGTYPE
#pragma tcc yasc_constexpr LNKTYPE
#pragma tcc yasc_constexpr SYMTYPE
#pragma tcc yasc_constexpr CHRTYPE
#pragma tcc yasc_constexpr BLKTYPE
#pragma tcc yasc_constexpr DIRTYPE
#pragma tcc yasc_constexpr FIFOTYPE
#pragma tcc yasc_constexpr CONTTYPE
#pragma tcc yasc_constexpr TSUID
#pragma tcc yasc_constexpr TSGID
#pragma tcc yasc_constexpr TSVTX
#pragma tcc yasc_constexpr TUREAD
#pragma tcc yasc_constexpr TUWRITE
#pragma tcc yasc_constexpr TUEXEC
#pragma tcc yasc_constexpr TGREAD
#pragma tcc yasc_constexpr TGWRITE
#pragma tcc yasc_constexpr TGEXEC
#pragma tcc yasc_constexpr TOREAD
#pragma tcc yasc_constexpr TOWRITE
#pragma tcc yasc_constexpr TOEXEC
#endif
#endif

#ifdef __YASC__
#pragma yasc import tar
#else
#endif

#endif
