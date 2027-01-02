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

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module ndbm (ndbm.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_NDBM_H
#define YASC_MODULE_NDBM_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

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

#ifndef YASC_MODULE_NDBM_BLOCKS


#define DBM_INSERT 0
#define DBM_REPLACE 1
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr DBM_INSERT
#pragma tcc yasc_constexpr DBM_REPLACE
#endif
#endif

#ifdef __YASC__
#pragma yasc import ndbm
#else
typedef __SIZE_TYPE__ size_t;
typedef uint16_t mode_t;
#ifndef __yasc_def_ndbm_datum
#define __yasc_def_ndbm_datum
typedef struct {
  void * dptr;
  size_t dsize;
} datum;
#endif
typedef struct dbm DBM;
__yasc_unimplemented("ndbm is not written yet") void dbm_close(DBM * db);
__yasc_unimplemented("ndbm is not written yet") DBM * dbm_open(char const * file, int open_flags, mode_t file_mode) __attribute__((__nonnull__(1)));
__yasc_unimplemented("ndbm is not written yet") datum dbm_fetch(DBM * db, datum key) __attribute__((__nonnull__(1)));
__yasc_unimplemented("ndbm is not written yet") int dbm_store(DBM * db, datum key, datum content, int store_mode) __attribute__((__nonnull__(1)));
__yasc_unimplemented("ndbm is not written yet") int dbm_delete(DBM * db, datum key) __attribute__((__nonnull__(1)));
__yasc_unimplemented("ndbm is not written yet") datum dbm_firstkey(DBM * db) __attribute__((__nonnull__(1)));
__yasc_unimplemented("ndbm is not written yet") datum dbm_nextkey(DBM * db) __attribute__((__nonnull__(1)));
__yasc_unimplemented("ndbm is not written yet") int dbm_error(DBM const * db) __attribute__((__nonnull__(1)));
__yasc_unimplemented("ndbm is not written yet") int dbm_clearerr(DBM * db) __attribute__((__nonnull__(1)));
#endif

#endif
