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

/* libc's <limits.h> (limits.yc): the char limits are those of this target's
 * plain char, unsigned on ARM and signed on x86. */

#include <limits.h>

#include "utest.h"

UTEST(limits, char_limits_follow_the_signedness_of_char) {
  const int is_signed = (char)-1 < 0;

  ASSERT_EQ(is_signed ? -128 : 0, CHAR_MIN);
  ASSERT_EQ(is_signed ? 127 : 255, CHAR_MAX);
  /* both are what a char promotes to: int */
  ASSERT_TRUE(CHAR_MIN - 1 < 0);
  ASSERT_TRUE(-1 < CHAR_MAX);
}

/* unsigned char and unsigned short promote to int here, so their limits are
 * int: an unsigned one would turn a negative operand into a huge value */
UTEST(limits, narrow_unsigned_limits_are_int) {
  ASSERT_EQ(255, UCHAR_MAX);
  ASSERT_EQ(65535, USHRT_MAX);
  ASSERT_TRUE(-1 < UCHAR_MAX);
  ASSERT_TRUE(-1 < USHRT_MAX);
  ASSERT_TRUE(UCHAR_MAX - 256 < 0);
  ASSERT_TRUE(USHRT_MAX - 65536 < 0);
}
