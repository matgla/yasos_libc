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
// THE SOFTWARE IS PROVIDED AS IS, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/*
 * `reallocarray`, against POSIX.1-2024 (XSH, the page shared with `realloc`).
 *
 * The function was born in OpenBSD 5.6 and Austin Group defect 1218 put it in
 * POSIX.1-2024, so the spec is short and exact -- "equivalent to realloc(ptr,
 * nelem * elsize) except that overflow in the multiplication shall be an error"
 * -- and every sentence of it is a case here:
 *
 *   - `[ENOMEM] The calculation nelem * elsize would overflow` -- in both
 *     factor orders, and with a null `ptr` too (the multiplication is checked
 *     before anything looks at the pointer).
 *   - "If size is non-zero and memory for the new object is not allocated,
 *     the old object shall not be deallocated" -- tested for BOTH ways an
 *     allocation can fail: the overflow and the allocator saying no. The
 *     second one is what a `free(p)` on the failure path would break.
 *   - "If ptr is a null pointer, ... equivalent to malloc()".
 *   - "The contents of the new object shall be the same ... up to the lesser
 *     of the new and old sizes" -- growing AND shrinking; nothing tests a
 *     shrink today.
 *
 * Where POSIX leaves the implementation a choice, the test accepts either
 * allowed answer and names the clause, so changing our branch is a decision
 * the diff can be read against rather than a test that goes red for no reason:
 *
 *   - The zero-size case is marked `[OB]`: either a null pointer with `errno`
 *     set to `EINVAL` (only when `ptr` is not null) or a pointer to an empty
 *     object. We take the second, through `stdlib/malloc.yc`'s `shrink`, which cannot
 *     return null: a null there would tell the caller it still owns the block,
 *     and the ownership checker would then let it be freed twice.
 *   - The `[CX]` feature-test macro is not honoured anywhere in this libc --
 *     every extension is visible unconditionally -- so nothing here checks it.
 *
 * `reallocarray` is defined by a yasc source, so the host's gcc build has no
 * `sut_reallocarray` to link against: this file is in HOST_SKIP and runs only
 * on QEMU, which also means the 32-bit `size_t` is the one under test.
 */

#include "utest.h"

#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <sys/mman.h>

#include "syscalls_stub.h"

void *sut_reallocarray(void *p, size_t n, size_t m);
void sut_free(void *p);
extern int sut_errno;

/* malloc's pools come from mmap: the host's */
static void pool_syscalls(int number, const void *args, syscall_result *result) {
  result->result = 0;
  result->err = -1;
  if (number == sys_mmap) {
    const mmap_context *ctx = (const mmap_context *)args;
    void *m = mmap(NULL, (size_t)ctx->length, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    *ctx->result = m == MAP_FAILED ? NULL : m;
  } else if (number == sys_munmap) {
    const munmap_context *ctx = (const munmap_context *)args;
    munmap(ctx->addr, (size_t)ctx->length);
  } else if (number == sys_mremap) {
    /* the shim has no remap: the copy path below takes it */
    *((const mremap_context *)args)->result = NULL;
  }
}

/* The four values a grown block of four ints carries, so "the contents are
   the same" is a check and not a comment. */
static int read_back(const int *v, int n) {
  int sum = 0;
  for (int i = 0; i < n; i++)
    sum += v[i];
  return sum;
}

UTEST(reallocarray, null_pointer_is_malloc) {
  RESET_FAKE(trigger_supervisor_call);
  trigger_supervisor_call_fake.custom_fake = pool_syscalls;
  /* "If ptr is a null pointer, reallocarray() shall be equivalent to malloc()"
     -- an initial allocation, not a reallocation, and no zeroing promised. */
  int *p = sut_reallocarray(NULL, 4, sizeof(int));
  ASSERT_TRUE(p != NULL);
  for (int i = 0; i < 4; i++)
    p[i] = i * 7;
  ASSERT_EQ(42, read_back(p, 4)); /* 0 + 7 + 14 + 21 */
  sut_free(p);
}

UTEST(reallocarray, growing_keeps_the_contents) {
  RESET_FAKE(trigger_supervisor_call);
  trigger_supervisor_call_fake.custom_fake = pool_syscalls;
  int *p = sut_reallocarray(NULL, 4, sizeof(int));
  ASSERT_TRUE(p != NULL);
  for (int i = 0; i < 4; i++)
    p[i] = i * 7;
  int *q = sut_reallocarray(p, 64, sizeof(int));
  ASSERT_TRUE(q != NULL);
  ASSERT_EQ(42, read_back(q, 4)); /* the old contents, up to the lesser size */
  /* q may be p (in-place growth is allowed): only the result is ever freed. */
  sut_free(q);
}

UTEST(reallocarray, shrinking_keeps_the_prefix) {
  RESET_FAKE(trigger_supervisor_call);
  trigger_supervisor_call_fake.custom_fake = pool_syscalls;
  /* "the contents ... the same as that of the old object prior to
     deallocation, up to the lesser of the new and old sizes": the lesser size
     is the new one here. */
  int *p = sut_reallocarray(NULL, 8, sizeof(int));
  ASSERT_TRUE(p != NULL);
  for (int i = 0; i < 8; i++)
    p[i] = i * 7;
  int *q = sut_reallocarray(p, 4, sizeof(int));
  ASSERT_TRUE(q != NULL);
  ASSERT_EQ(42, read_back(q, 4)); /* the first four: 0 + 7 + 14 + 21 */
  sut_free(q);
}

UTEST(reallocarray, overflow_is_enomem_and_the_block_stays) {
  RESET_FAKE(trigger_supervisor_call);
  trigger_supervisor_call_fake.custom_fake = pool_syscalls;
  int *q = sut_reallocarray(NULL, 4, sizeof(int));
  ASSERT_TRUE(q != NULL);
  for (int i = 0; i < 4; i++)
    q[i] = i * 7;
  /* "[ENOMEM] The calculation nelem * elsize would overflow", in both factor
     orders: a check written on one of them only misses the other. */
  sut_errno = 0;
  ASSERT_TRUE(sut_reallocarray(q, SIZE_MAX / 2 + 2, 2) == NULL);
  ASSERT_EQ(ENOMEM, sut_errno);
  ASSERT_TRUE(sut_reallocarray(q, 2, SIZE_MAX) == NULL);
  /* the old object is untouched: it was never deallocated nor relocated */
  ASSERT_EQ(42, read_back(q, 4)); /* the block was not deallocated nor moved */
  sut_free(q);
}

UTEST(reallocarray, null_pointer_with_an_overflowing_product) {
  RESET_FAKE(trigger_supervisor_call);
  trigger_supervisor_call_fake.custom_fake = pool_syscalls;
  /* The multiplication is an error before the null pointer is anything: a
     wrapped product would reach malloc as a small size and "succeed". */
  sut_errno = 0;
  ASSERT_TRUE(sut_reallocarray(NULL, SIZE_MAX / 2 + 2, 2) == NULL);
  ASSERT_EQ(ENOMEM, sut_errno);
  ASSERT_TRUE(sut_reallocarray(NULL, SIZE_MAX, SIZE_MAX) == NULL);
  ASSERT_EQ(ENOMEM, sut_errno);
}

UTEST(reallocarray, a_large_factor_is_not_refused) {
  RESET_FAKE(trigger_supervisor_call);
  trigger_supervisor_call_fake.custom_fake = pool_syscalls;
  /* A product that fits is not an error, however one of the factors looks:
     this is what OpenBSD's MUL_NO_OVERFLOW shortcut exists to skip, and what
     a version of it written with >= in place of the exact division refuses. */
  int *p = sut_reallocarray(NULL, 65537, 1);
  ASSERT_TRUE(p != NULL);
  sut_free(p);
}

UTEST(reallocarray, out_of_memory_is_enomem_and_the_block_stays) {
  RESET_FAKE(trigger_supervisor_call);
  trigger_supervisor_call_fake.custom_fake = pool_syscalls;
  int *q = sut_reallocarray(NULL, 4, sizeof(int));
  ASSERT_TRUE(q != NULL);
  for (int i = 0; i < 4; i++)
    q[i] = i * 7;
  /* The other way an allocation fails: SIZE_MAX - 1 fits the multiplication,
     so this is the allocator refusing, not the check -- and "the old object
     shall not be deallocated" still holds. */
  sut_errno = 0;
  ASSERT_TRUE(sut_reallocarray(q, SIZE_MAX / 2, 2) == NULL);
  ASSERT_EQ(ENOMEM, sut_errno);
  ASSERT_EQ(42, read_back(q, 4)); /* the block was not deallocated nor moved */
  sut_free(q);
}

UTEST(reallocarray, a_zero_factor_is_not_an_overflow) {
  RESET_FAKE(trigger_supervisor_call);
  trigger_supervisor_call_fake.custom_fake = pool_syscalls;
  int *q = sut_reallocarray(NULL, 4, sizeof(int));
  ASSERT_TRUE(q != NULL);
  for (int i = 0; i < 4; i++)
    q[i] = i * 7;
  /* SIZE_MAX with a count of nothing is zero, not an overflow: a check that
     divides by the wrong factor, or that forgets the m == 0 case, calls this
     ENOMEM. The [OB] clause allows either answer for a zero size, so the
     block is finished off down whichever branch was taken -- and once: the
     empty object took it over, so reading it back would be wrong there. */
  sut_errno = 0;
  void *z = sut_reallocarray(q, 0, SIZE_MAX);
  if (z == NULL) {
    ASSERT_EQ(EINVAL, sut_errno);
    ASSERT_EQ(42, read_back(q, 4)); /* the null branch: nothing was freed */
    sut_free(q);
  } else {
    sut_free(z); /* the empty object is all that is left of the block */
  }

  /* The other factor order, on a fresh block. */
  q = sut_reallocarray(NULL, 4, sizeof(int));
  ASSERT_TRUE(q != NULL);
  for (int i = 0; i < 4; i++)
    q[i] = i * 7;
  sut_errno = 0;
  z = sut_reallocarray(q, SIZE_MAX, 0);
  if (z == NULL) {
    ASSERT_EQ(EINVAL, sut_errno);
    ASSERT_EQ(42, read_back(q, 4));
    sut_free(q);
  } else {
    sut_free(z);
  }
}

UTEST(reallocarray, zero_size_on_a_null_pointer) {
  RESET_FAKE(trigger_supervisor_call);
  trigger_supervisor_call_fake.custom_fake = pool_syscalls;
  /* The same [OB] clause, with a null pointer: there errno is not required
     either way, so only "nothing usable leaked into the caller" is checked. */
  sut_errno = 0;
  void *z = sut_reallocarray(NULL, 0, 0);
  if (z != NULL)
    sut_free(z);
}
