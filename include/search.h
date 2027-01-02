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

/* C header of yasc module search (search.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SEARCH_H
#define YASC_MODULE_SEARCH_H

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

#ifndef YASC_MODULE_SEARCH_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import search
#else
typedef __SIZE_TYPE__ size_t;
#ifndef __yasc_def_search_entry
#define __yasc_def_search_entry
typedef struct entry {
  char * key;
  void * data;
} ENTRY;
#endif
#ifndef __yasc_def_search_FIND
#define __yasc_def_search_FIND
typedef enum {
  FIND, ENTER
} ACTION;
#endif
#ifndef __yasc_def_search_preorder
#define __yasc_def_search_preorder
typedef enum {
  preorder, postorder, endorder, leaf
} VISIT;
#endif
typedef void posix_tnode;
__yasc_unimplemented("the hash table is not written yet") int hcreate(size_t nel);
__yasc_unimplemented("the hash table is not written yet") void hdestroy(void);
__yasc_unimplemented("the hash table is not written yet") ENTRY * hsearch(ENTRY item, ACTION action);
__yasc_unimplemented("linear search is not written yet") void * lfind(void const * key, void const * base, size_t const * nelp, size_t width, int(* compar) (void const * a, void const * b)) __attribute__((__nonnull__(1, 2, 3, 5)));
__yasc_unimplemented("linear search is not written yet") void * lsearch(void const * key, void * base, size_t * nelp, size_t width, int(* compar) (void const * a, void const * b)) __attribute__((__nonnull__(1, 2, 3, 5)));
__yasc_unimplemented("binary trees are not written yet") posix_tnode * tsearch(void const * key, posix_tnode * * rootp, int(* compar) (void const * a, void const * b)) __attribute__((__nonnull__(1, 2, 3)));
__yasc_unimplemented("binary trees are not written yet") posix_tnode * tfind(void const * key, posix_tnode * const * rootp, int(* compar) (void const * a, void const * b)) __attribute__((__nonnull__(1, 2, 3)));
__yasc_unimplemented("binary trees are not written yet") void * tdelete(void const * key, posix_tnode * * rootp, int(* compar) (void const * a, void const * b)) __attribute__((__nonnull__(1, 2, 3)));
__yasc_unimplemented("binary trees are not written yet") void twalk(posix_tnode const * root, void(* action) (posix_tnode const * node, VISIT which, int depth)) __attribute__((__nonnull__(2)));
__yasc_unimplemented("queues are not written yet") void insque(void * element, void * pred) __attribute__((__nonnull__(1)));
__yasc_unimplemented("queues are not written yet") void remque(void * element) __attribute__((__nonnull__(1)));
#endif

#endif
