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

/* C header of yasc module sys.xattr (xattr.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_XATTR_H
#define YASC_MODULE_SYS_XATTR_H
#include <sys/types.h>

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

#ifndef YASC_MODULE_SYS_XATTR_BLOCKS

#define XATTR_CREATE 1
#define XATTR_REPLACE 2
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr XATTR_CREATE
#pragma tcc yasc_constexpr XATTR_REPLACE
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.xattr
#else
__yasc_unimplemented("the kernel has no extended attributes") ssize_t getxattr(char const * path, char const * name, void * value, size_t size) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("the kernel has no extended attributes") ssize_t lgetxattr(char const * path, char const * name, void * value, size_t size) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("the kernel has no extended attributes") ssize_t fgetxattr(int fd, char const * name, void * value, size_t size) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the kernel has no extended attributes") ssize_t listxattr(char const * path, char * list, size_t size) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the kernel has no extended attributes") ssize_t llistxattr(char const * path, char * list, size_t size) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the kernel has no extended attributes") ssize_t flistxattr(int fd, char * list, size_t size);
__yasc_unimplemented("the kernel has no extended attributes") int setxattr(char const * path, char const * name, void const * value, size_t size, int flags) __attribute__((__nonnull__(1, 2, 3)));
__yasc_unimplemented("the kernel has no extended attributes") int lsetxattr(char const * path, char const * name, void const * value, size_t size, int flags) __attribute__((__nonnull__(1, 2, 3)));
__yasc_unimplemented("the kernel has no extended attributes") int fsetxattr(int fd, char const * name, void const * value, size_t size, int flags) __attribute__((__nonnull__(2, 3)));
#endif

#endif
