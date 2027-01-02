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

/* C header of yasc module sys._attrs (_attrs.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS__ATTRS_H
#define YASC_MODULE_SYS__ATTRS_H

#ifndef YASC_MODULE_SYS__ATTRS_BLOCKS

#if defined ( __GNUC__ ) || defined ( __TINYC__ )
#define __yl_malloc __attribute__((__malloc__))
#define __yl_nonnull(...) __attribute__((__nonnull__(__VA_ARGS__)))
#define __yl_returns_nonnull __attribute__((__returns_nonnull__))
#define __yl_alloc_size(...) __attribute__((__alloc_size__(__VA_ARGS__)))
#define __yl_noreturn __attribute__((__noreturn__))
#else
#define __yl_malloc 
#define __yl_nonnull(...) 
#define __yl_returns_nonnull 
#define __yl_alloc_size(...) 
#define __yl_noreturn 
#endif
#if defined ( __TINYC__ ) || ( defined ( __GNUC__ ) && ! defined ( __clang__ ) && __GNUC__ >= 11 )
#define __yl_dealloc(dealloc, arg) __attribute__((__malloc__(dealloc, arg)))
#else
#define __yl_dealloc(dealloc, arg) 
#endif
#if defined ( __TINYC__ ) || ( defined ( __GNUC__ ) && ! defined ( __clang__ ) && __GNUC__ >= 14 )
#define __yl_cstr(n) __attribute__((__null_terminated_string_arg__(n)))
#else
#define __yl_cstr(n) 
#endif
#if defined ( __TINYC__ ) || ( defined ( __GNUC__ ) && ! defined ( __clang__ ) && __GNUC__ >= 10 )
#define __yl_access(mode, ref, size) __attribute__((__access__(mode, ref, size)))
#else
#define __yl_access(mode, ref, size) 
#endif
#if defined ( __TINYC__ ) && __has_attribute ( __yasc_unsafe__ )
#define __yl_unsafe(why) __attribute__((__yasc_unsafe__(why)))
#else
#define __yl_unsafe(why) 
#endif
#if defined ( __TINYC__ ) && __has_attribute ( __yasc_unimplemented__ )
#define __yl_unimplemented(why) __attribute__((__yasc_unimplemented__(why)))
#else
#define __yl_unimplemented(why) 
#endif
#if defined ( __TINYC__ ) && __has_attribute ( __yasc_discard__ )
#define __yl_discard __attribute__((__yasc_discard__))
#else
#define __yl_discard 
#endif
#if defined ( __TINYC__ ) && __has_attribute ( __yasc_view__ )
#define __yl_view __attribute__((__yasc_view__))
#define __yl_view_maybe __attribute__((__yasc_view__, __yasc_maybe__))
#else
#define __yl_view 
#define __yl_view_maybe 
#endif
#if defined ( __TINYC__ ) && __has_attribute ( __yasc_c_api__ )
#define __yl_c_api(n, ...) __attribute__((__yasc_c_api__(n, __VA_ARGS__)))
#else
#define __yl_c_api(n, ...) 
#endif
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr __yl_malloc
#pragma tcc yasc_constexpr __yl_nonnull
#pragma tcc yasc_constexpr __yl_returns_nonnull
#pragma tcc yasc_constexpr __yl_alloc_size
#pragma tcc yasc_constexpr __yl_noreturn
#pragma tcc yasc_constexpr __yl_dealloc
#pragma tcc yasc_constexpr __yl_cstr
#pragma tcc yasc_constexpr __yl_access
#pragma tcc yasc_constexpr __yl_unsafe
#pragma tcc yasc_constexpr __yl_unimplemented
#pragma tcc yasc_constexpr __yl_discard
#pragma tcc yasc_constexpr __yl_view
#pragma tcc yasc_constexpr __yl_view_maybe
#pragma tcc yasc_constexpr __yl_c_api
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys._attrs
#else
#endif

#endif
