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

/* C header of yasc module cpio (cpio.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_CPIO_H
#define YASC_MODULE_CPIO_H

#ifndef YASC_MODULE_CPIO_BLOCKS

#define C_IRUSR 0000400
#define C_IWUSR 0000200
#define C_IXUSR 0000100
#define C_IRGRP 0000040
#define C_IWGRP 0000020
#define C_IXGRP 0000010
#define C_IROTH 0000004
#define C_IWOTH 0000002
#define C_IXOTH 0000001
#define C_ISUID 0004000
#define C_ISGID 0002000
#define C_ISVTX 0001000
#define C_ISDIR 0040000
#define C_ISFIFO 0010000
#define C_ISREG 0100000
#define C_ISBLK 0060000
#define C_ISCHR 0020000
#define C_ISCTG 0110000
#define C_ISLNK 0120000
#define C_ISSOCK 0140000
#define MAGIC "070707"
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr C_IRUSR
#pragma tcc yasc_constexpr C_IWUSR
#pragma tcc yasc_constexpr C_IXUSR
#pragma tcc yasc_constexpr C_IRGRP
#pragma tcc yasc_constexpr C_IWGRP
#pragma tcc yasc_constexpr C_IXGRP
#pragma tcc yasc_constexpr C_IROTH
#pragma tcc yasc_constexpr C_IWOTH
#pragma tcc yasc_constexpr C_IXOTH
#pragma tcc yasc_constexpr C_ISUID
#pragma tcc yasc_constexpr C_ISGID
#pragma tcc yasc_constexpr C_ISVTX
#pragma tcc yasc_constexpr C_ISDIR
#pragma tcc yasc_constexpr C_ISFIFO
#pragma tcc yasc_constexpr C_ISREG
#pragma tcc yasc_constexpr C_ISBLK
#pragma tcc yasc_constexpr C_ISCHR
#pragma tcc yasc_constexpr C_ISCTG
#pragma tcc yasc_constexpr C_ISLNK
#pragma tcc yasc_constexpr C_ISSOCK
#pragma tcc yasc_constexpr MAGIC
#endif
#endif

#ifdef __YASC__
#pragma yasc import cpio
#else
#endif

#endif
