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

#include <limits.h>

#include "../../libm/include/math.h"
#include "utest.h"

typedef union {
  double value;
  unsigned long long bits;
} double_bits;

typedef union {
  float value;
  unsigned int bits;
} float_bits;

long double sut_fmaxl(long double left, long double right);
double sut_fmax(double left, double right);
float sut_fmaxf(float left, float right);
double sut_fmin(double left, double right);
float sut_fminf(float left, float right);
long double sut_fminl(long double left, long double right);
int sut_ilogb(double value);
int sut_ilogbf(float value);
int sut_ilogbl(long double value);
/* __divdc3 is the compiler runtime's now (tinycc lib/fp/soft/divc3.c, tested
   there by tests/ir_tests/912_complex_div_runtime.c) */

static double make_double(unsigned long long bits) {
  double_bits repr;

  repr.bits = bits;
  return repr.value;
}

static unsigned int make_bits_f(float value) {
  float_bits repr;

  repr.value = value;
  return repr.bits;
}

static float make_float(unsigned int bits) {
  float_bits repr;

  repr.bits = bits;
  return repr.value;
}

UTEST(math_runtime_tests, fmaxl_picks_larger_value) {
  ASSERT_EQ(4.0L, sut_fmaxl(4.0L, 3.0L));
  ASSERT_EQ(7.5L, sut_fmaxl(-1.0L, 7.5L));
  ASSERT_EQ(0.0L, sut_fmaxl(-0.0L, 0.0L));
}

UTEST(math_runtime_tests, ilogbl_returns_unbiased_exponent) {
  ASSERT_EQ(0, sut_ilogbl(1.0L));
  ASSERT_EQ(5, sut_ilogbl(32.0L));
  ASSERT_EQ(-3, sut_ilogbl(0.125L));
  ASSERT_EQ(FP_ILOGB0, sut_ilogbl(0.0L));
}

UTEST(math_runtime_tests, ilogb_and_ilogbf_follow_ilogbl_for_finite_values) {
  ASSERT_EQ(3, sut_ilogb(8.0));
  ASSERT_EQ(-4, sut_ilogb(0.0625));
  ASSERT_EQ(4, sut_ilogbf(16.0f));
  ASSERT_EQ(-2, sut_ilogbf(0.25f));
}

UTEST(math_runtime_tests, ilogb_family_handles_zero_nan_and_infinity) {
  const double infinity = make_double(0x7ff0000000000000ULL);
  const double nan = make_double(0x7ff8000000000000ULL);
  const float infinityf = make_float(0x7f800000U);
  const float nanf = make_float(0x7fc00000U);

  ASSERT_EQ(FP_ILOGB0, sut_ilogb(0.0));
  ASSERT_EQ(FP_ILOGB0, sut_ilogbf(0.0f));
  ASSERT_EQ(FP_ILOGB0, sut_ilogbl(0.0L));

  ASSERT_EQ(INT_MAX, sut_ilogb(infinity));
  ASSERT_EQ(INT_MAX, sut_ilogbf(infinityf));
  ASSERT_EQ(INT_MAX, sut_ilogbl((long double)infinity));

  ASSERT_EQ(FP_ILOGBNAN, sut_ilogb(nan));
  ASSERT_EQ(FP_ILOGBNAN, sut_ilogbf(nanf));
  ASSERT_EQ(FP_ILOGBNAN, sut_ilogbl((long double)nan));
}

static int sign_of(long double value) {
  double_bits repr;

  repr.value = (double)value;
  return (int)(repr.bits >> 63);
}

UTEST(math_runtime_tests, fmaxl_ignores_a_nan_argument) {
  const long double nan = (long double)make_double(0x7ff8000000000000ULL);
  long double both;

  ASSERT_EQ(2.0L, sut_fmaxl(nan, 2.0L));
  ASSERT_EQ(-3.0L, sut_fmaxl(-3.0L, nan));
  both = sut_fmaxl(nan, nan);
  ASSERT_TRUE(both != both);
}

UTEST(math_runtime_tests, fmaxl_prefers_positive_zero) {
  ASSERT_EQ(0, sign_of(sut_fmaxl(-0.0L, 0.0L)));
  ASSERT_EQ(0, sign_of(sut_fmaxl(0.0L, -0.0L)));
  ASSERT_EQ(1, sign_of(sut_fmaxl(-0.0L, -0.0L)));
}

UTEST(math_runtime_tests, fmaxl_handles_infinities) {
  const long double infinity = (long double)make_double(0x7ff0000000000000ULL);

  ASSERT_EQ(infinity, sut_fmaxl(infinity, 1.0e300L));
  ASSERT_EQ(-5.0L, sut_fmaxl(-infinity, -5.0L));
}

UTEST(math_runtime_tests, ilogb_family_normalises_subnormals) {
  /* the smallest double subnormal is 2^-1074, the largest 2^-1022 - ulp */
  ASSERT_EQ(-1074, sut_ilogb(make_double(0x0000000000000001ULL)));
  ASSERT_EQ(-1073, sut_ilogb(make_double(0x0000000000000003ULL)));
  ASSERT_EQ(-1023, sut_ilogb(make_double(0x000fffffffffffffULL)));
  ASSERT_EQ(-1023, sut_ilogb(make_double(0x0008000000000000ULL)));
  ASSERT_EQ(-1074, sut_ilogbl((long double)make_double(0x1ULL)));
  ASSERT_EQ(-1074, sut_ilogb(-make_double(0x1ULL)));
  /* float subnormals are normal doubles */
  ASSERT_EQ(-149, sut_ilogbf(make_float(0x00000001U)));
  ASSERT_EQ(-127, sut_ilogbf(make_float(0x00400000U)));
}

UTEST(math_runtime_tests, ilogb_family_handles_extremes_and_signs) {
  ASSERT_EQ(-1022, sut_ilogb(make_double(0x0010000000000000ULL)));
  ASSERT_EQ(1023, sut_ilogb(make_double(0x7fefffffffffffffULL)));
  ASSERT_EQ(127, sut_ilogbf(make_float(0x7f7fffffU)));
  ASSERT_EQ(-126, sut_ilogbf(make_float(0x00800000U)));
  ASSERT_EQ(3, sut_ilogb(-8.0));
  ASSERT_EQ(3, sut_ilogb(15.999));
  ASSERT_EQ(FP_ILOGB0, sut_ilogb(-0.0));
  ASSERT_EQ(INT_MAX, sut_ilogb(-make_double(0x7ff0000000000000ULL)));
}

UTEST(math_runtime_tests, fmin_picks_smaller_value) {
  ASSERT_EQ(3.0, sut_fmin(4.0, 3.0));
  ASSERT_EQ(-1.0, sut_fmin(-1.0, 7.5));
  ASSERT_EQ(-2.5f, sut_fminf(-2.5f, 1.0f));
  ASSERT_EQ(-4.0L, sut_fminl(-4.0L, 9.0L));
}

UTEST(math_runtime_tests, fmin_ignores_a_nan_argument) {
  const double nan = make_double(0x7ff8000000000000ULL);
  const float nanf = make_float(0x7fc00000U);
  double both;

  ASSERT_EQ(2.0, sut_fmin(nan, 2.0));
  ASSERT_EQ(-3.0, sut_fmin(-3.0, nan));
  ASSERT_EQ(1.5f, sut_fminf(nanf, 1.5f));
  both = sut_fmin(nan, nan);
  ASSERT_TRUE(both != both);
}

UTEST(math_runtime_tests, fmin_prefers_negative_zero) {
  ASSERT_EQ(1, sign_of(sut_fmin(-0.0, 0.0)));
  ASSERT_EQ(1, sign_of(sut_fmin(0.0, -0.0)));
  ASSERT_EQ(0, sign_of(sut_fmin(0.0, 0.0)));
}

UTEST(math_runtime_tests, float_and_double_fmax_match_fmaxl) {
  const float nanf = make_float(0x7fc00000U);

  ASSERT_EQ(4.0, sut_fmax(4.0, 3.0));
  ASSERT_EQ(0, sign_of(sut_fmax(-0.0, 0.0)));
  ASSERT_EQ(7.5f, sut_fmaxf(-1.0f, 7.5f));
  ASSERT_EQ(2.0f, sut_fmaxf(nanf, 2.0f));
  ASSERT_EQ(0u, make_bits_f(sut_fmaxf(-0.0f, 0.0f)) >> 31);
}
