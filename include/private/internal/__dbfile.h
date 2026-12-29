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

/* C header of yasc module internal.dbfile (dbfile.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_INTERNAL_DBFILE_H
#define YASC_MODULE_INTERNAL_DBFILE_H
#include <stddef.h>
#include <stdbool.h>

#ifdef __YASC__
#pragma yasc import internal.dbfile
#else
#ifndef __yasc_def_internal_dbfile_db_file
#define __yasc_def_internal_dbfile_db_file
struct db_file {
  int fd;
  size_t pos, end;
  char chunk[128];
  char * line;
  size_t cap;
};
#endif
int __db_open(struct db_file * db, char const * path, char const * builtin) __attribute__((__nonnull__(1, 2, 3)));
void __db_close(struct db_file * db) __attribute__((__nonnull__(1)));
int __db_next_line(struct db_file * db) __attribute__((__nonnull__(1)));
bool __db_fields(char * line, size_t n, size_t at[], size_t * end) __attribute__((__nonnull__(1, 3, 4)));
bool __db_id(char const * s, unsigned long max, unsigned long * value) __attribute__((__nonnull__(1, 3)));
#endif

#endif
