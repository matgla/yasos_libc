// Copyright (c) 2025 Mateusz Stadnik <matgla@live.com>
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

#include "syscalls_stub.h"

DEFINE_FFF_GLOBALS

DEFINE_FAKE_VOID_FUNC(trigger_supervisor_call, int, const void *,
                      syscall_result *);

/* Host stub for ARM-only __call_with_got (calls func, ignores got_base) */
void __call_with_got(void (*func)(void), void *got_base) {
  (void)got_base;
  func();
}
/* arm/vfork.yc ends in an `svc 0` of its own, so the suite does not link it:
 * this stands in for it.  It returns test_vfork_result (-1 by default, errno
 * then test_vfork_errno) and counts its calls; 0 takes the caller down its
 * child path, a pid down the parent's. */
extern int sut_errno;
int test_vfork_calls;
int test_vfork_result = -1;
int test_vfork_errno;
int vfork(void);
int vfork(void) {
  test_vfork_calls++;
  if (test_vfork_result < 0)
    sut_errno = test_vfork_errno;
  return test_vfork_result;
}
