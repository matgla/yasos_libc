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

#include "utest.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#include "syscalls_stub.h"

int sut_sprintf(char *dst, const char *fmt, ...);

UTEST(sprintf, basic_formats) {
  char buf[128];

  sut_sprintf(buf, "int=%d hex=%x str=%s char=%c", 42, 0x2A, "hello", 'A');
  ASSERT_STREQ(buf, "int=42 hex=2a str=hello char=A");

  sut_sprintf(buf, "%u %o %X", 255u, 255, 255);
  ASSERT_STREQ(buf, "255 377 FF");
}

UTEST(sprintf, size_intmax_ptrdiff_modifiers) {
  char buf[128];

  sut_sprintf(buf, "%zu %zd %zx %zX %zo", (size_t)4096, (ssize_t)-7,
              (size_t)0xbeef, (size_t)0xbeef, (size_t)8);
  ASSERT_STREQ(buf, "4096 -7 beef BEEF 10");

  sut_sprintf(buf, "[%5zu|%-5zu|%05zu]", (size_t)42, (size_t)42, (size_t)42);
  ASSERT_STREQ(buf, "[   42|42   |00042]");

  /* the argument after a z conversion is read from the right slot */
  sut_sprintf(buf, "%zu,%d", (size_t)3, 9);
  ASSERT_STREQ(buf, "3,9");

  sut_sprintf(buf, "%jd %ju %jx", (intmax_t)-5000000000LL,
              (uintmax_t)5000000000ULL, (uintmax_t)0x123456789aULL);
  ASSERT_STREQ(buf, "-5000000000 5000000000 123456789a");

  sut_sprintf(buf, "%td %tu,%d", (ptrdiff_t)-12, (ptrdiff_t)12, 1);
  ASSERT_STREQ(buf, "-12 12,1");
}

UTEST(sprintf, floating_point_fixed_format) {
  char buf[128];

  sut_sprintf(buf, "%f", 1.5);
  ASSERT_STREQ(buf, "1.500000");

  sut_sprintf(buf, "%.2f", 1.5);
  ASSERT_STREQ(buf, "1.50");

  sut_sprintf(buf, "%8.2f", 1.5);
  ASSERT_STREQ(buf, "    1.50");

  sut_sprintf(buf, "%08.2f", 1.5);
  ASSERT_STREQ(buf, "00001.50");

  sut_sprintf(buf, "%-8.2f", 1.5);
  ASSERT_STREQ(buf, "1.50    ");
}

UTEST(sprintf, floating_point_rounding_and_signs) {
  char buf[128];

  sut_sprintf(buf, "%.2f", 9.999);
  ASSERT_STREQ(buf, "10.00");

  sut_sprintf(buf, "%.0f", 2.6);
  ASSERT_STREQ(buf, "3");

  sut_sprintf(buf, "%+.2f", 1.5);
  ASSERT_STREQ(buf, "+1.50");

  sut_sprintf(buf, "% .2f", 1.5);
  ASSERT_STREQ(buf, " 1.50");

  sut_sprintf(buf, "%.2f", -0.0);
  ASSERT_STREQ(buf, "-0.00");
}

UTEST(sprintf, floating_point_special_values) {
  char buf[128];
  double inf = 1.0 / 0.0;
  double nan = 0.0 / 0.0;

  sut_sprintf(buf, "%f", inf);
  ASSERT_STREQ(buf, "inf");

  sut_sprintf(buf, "%F", inf);
  ASSERT_STREQ(buf, "INF");

  sut_sprintf(buf, "%+f", inf);
  ASSERT_STREQ(buf, "+inf");

  sut_sprintf(buf, "%f", -inf);
  ASSERT_STREQ(buf, "-inf");

  sut_sprintf(buf, "%f", nan);
  ASSERT_STREQ(buf, "nan");

  sut_sprintf(buf, "%G", inf);
  ASSERT_STREQ(buf, "INF");

  sut_sprintf(buf, "%g", nan);
  ASSERT_STREQ(buf, "nan");
}

UTEST(sprintf, floating_point_general_format) {
  char buf[128];

  sut_sprintf(buf, "%g", 12.3400);
  ASSERT_STREQ(buf, "12.34");

  sut_sprintf(buf, "%g", 1234567.0);
  ASSERT_STREQ(buf, "1.23457e+06");

  sut_sprintf(buf, "%G", 1234567.0);
  ASSERT_STREQ(buf, "1.23457E+06");

  sut_sprintf(buf, "%g", 0.0001234);
  ASSERT_STREQ(buf, "0.0001234");

  sut_sprintf(buf, "%g", 0.00001234);
  ASSERT_STREQ(buf, "1.234e-05");

  sut_sprintf(buf, "%.0g", 12.34);
  ASSERT_STREQ(buf, "1e+01");

  sut_sprintf(buf, "%#g", 12.0);
  ASSERT_STREQ(buf, "12.0000");

  sut_sprintf(buf, "%+10.3g", 12.34);
  ASSERT_STREQ(buf, "     +12.3");
}

UTEST(sprintf, floating_point_scientific_format) {
  char buf[128];

  /* the argument is consumed: the ones after it are not shifted */
  sut_sprintf(buf, "%e|%d|%.3e|%s", -1.045370e+26, 7, 12345.678, "end");
  ASSERT_STREQ(buf, "-1.045370e+26|7|1.235e+04|end");

  sut_sprintf(buf, "%E %.0e %#.0e", 1e-10, 15.0, 25.0);
  ASSERT_STREQ(buf, "1.000000E-10 2e+01 2.e+01");

  sut_sprintf(buf, "%e %e", 0.0, -0.0);
  ASSERT_STREQ(buf, "0.000000e+00 -0.000000e+00");

  sut_sprintf(buf, "[%14.2e][%-12.2e][%012.2e][%+.1e]", 1.5, 1.5, -1.5, 9.96);
  ASSERT_STREQ(buf, "[      1.50e+00][1.50e+00    ][-0001.50e+00][+1.0e+01]");

  sut_sprintf(buf, "%.16e %.3e", 1.7976931348623157e308, 4.9406564584124654e-324);
  ASSERT_STREQ(buf, "1.7976931348623157e+308 4.941e-324");

  sut_sprintf(buf, "%e %E", 1.0 / 0.0, -1.0 / 0.0);
  ASSERT_STREQ(buf, "inf -INF");
}

UTEST(sprintf, floating_point_digits_are_exact) {
  char buf[400];

  sut_sprintf(buf, "%.17g %.17g %f", 0.1, 3.6300000262260426, 1e22);
  ASSERT_STREQ(buf, "0.10000000000000001 3.6300000262260426 10000000000000000000000.000000");

  /* a tie of the exact value goes to the even digit */
  sut_sprintf(buf, "%.0f %.0f %.0f %.1f %.2f", 0.5, 1.5, 2.5, 0.25, 1.005);
  ASSERT_STREQ(buf, "0 2 2 0.2 1.00");

  sut_sprintf(buf, "%.0f %.3f %.1f", 0.4, 0.0004, 999.96);
  ASSERT_STREQ(buf, "0 0.000 1000.0");

  sut_sprintf(buf, "%.55f", 0.1);
  ASSERT_STREQ(buf, "0.1000000000000000055511151231257827021181583404541015625");

  sut_sprintf(buf, "%g %g %.3g %g", 1.5e10, 999999.5, 999.6, 100000.0);
  ASSERT_STREQ(buf, "1.5e+10 1e+06 1e+03 100000");

  /* every digit asked for is there */
  ASSERT_EQ(202, sut_sprintf(buf, "%.200f", 1.0));
  ASSERT_EQ('0', buf[201]);
  ASSERT_EQ('\0', buf[202]);
  ASSERT_EQ(309, sut_sprintf(buf, "%.0f", 1.7976931348623157e308));
  ASSERT_EQ(0, strncmp(buf, "179769313486231570814527423731704356798070567525844", 51));
}

UTEST(sprintf, floating_point_hexadecimal_format) {
  char buf[128];

  sut_sprintf(buf, "%a %A %a %a", 1.0, 0.1, 0.0, -2.5);
  ASSERT_STREQ(buf, "0x1p+0 0X1.999999999999AP-4 0x0p+0 -0x1.4p+1");

  sut_sprintf(buf, "%.2a %.0a %#.0a %.15a", 0.1, 1.0, 1.0, 1.5);
  ASSERT_STREQ(buf, "0x1.9ap-4 0x1p+0 0x1.p+0 0x1.800000000000000p+0");

  sut_sprintf(buf, "[%10a][%010a][%-10a]", 1.0, 1.0, 1.0);
  ASSERT_STREQ(buf, "[    0x1p+0][0x00001p+0][0x1p+0    ]");
}

UTEST(sprintf, zero_flag_does_not_pad_infinity) {
  char buf[32];

  sut_sprintf(buf, "[%06f][%-6g]", 1.0 / 0.0, 1.0 / 0.0);
  ASSERT_STREQ(buf, "[   inf][inf   ]");
}

UTEST(sprintf, precision_star_string) {
  char buf[64];
  const char *s = "abcdefgh";

  sut_sprintf(buf, "p=%.*s", 3, s);
  ASSERT_STREQ(buf, "p=abc");

  sut_sprintf(buf, "p=%.*s", 0, s);
  ASSERT_STREQ(buf, "p=");

  sut_sprintf(buf, "p=%.*s", 10, s);
  ASSERT_STREQ(buf, "p=abcdefgh");

  /* embedded use */
  sut_sprintf(buf, "X%.*sY", 4, s);
  ASSERT_STREQ(buf, "XabcdY");
}

UTEST(sprintf, precision_star_integer) {
  char buf[64];

  /* precision pads with zeros on integers */
  sut_sprintf(buf, "%.*d", 5, 42);
  ASSERT_STREQ(buf, "00042");

  /* precision 0 and value 0 -> empty conversion for integer */
  sut_sprintf(buf, "v=%.*d", 0, 0);
  ASSERT_STREQ(buf, "v=");

  /* negative precision is ignored (treated as unspecified) */
  sut_sprintf(buf, "%.*d", -1, 42);
  ASSERT_STREQ(buf, "42");
}

UTEST(sprintf, width_and_precision_star) {
  char buf[64];

  /* width + precision from arguments */
  sut_sprintf(buf, "[%*.*s]", 6, 3, "abcdef");
  ASSERT_STREQ(buf, "[   abc]");

  /* width smaller than precision -> precision limits */
  sut_sprintf(buf, "[%*.*s]", 2, 4, "abcdef");
  ASSERT_STREQ(buf, "[abcd]");
}

UTEST(sprintf, mixed_cases_and_edge_conditions) {
  char buf[128];

  /* combination: integer precision with surrounding text */
  sut_sprintf(buf, "n=%.*d!", 3, 7);
  ASSERT_STREQ(buf, "n=007!");

  /* precision 0 for non-zero integer prints nothing for zero value only */
  sut_sprintf(buf, "z=%.*d", 0, 0);
  ASSERT_STREQ(buf, "z=");

  /* ensure behavior with larger precision than digits */
  sut_sprintf(buf, "%.*d", 6, -123);
  ASSERT_STREQ(buf, "-000123");
}

UTEST(sprintf, cppref_example) {
  char buf[128];
  const char *s = "Hello";
  sut_sprintf(buf, "Strings:\n"); // same as puts("Strings");
  ASSERT_STREQ(buf, "Strings:\n");
  sut_sprintf(buf, " padding:\n");
  ASSERT_STREQ(buf, " padding:\n");
  sut_sprintf(buf, "\t[%10s]\n", s);
  ASSERT_STREQ(buf, "\t[     Hello]\n");
  sut_sprintf(buf, "\t[%-10s]\n", s);
  ASSERT_STREQ(buf, "\t[Hello     ]\n");
  sut_sprintf(buf, "\t[%*s]\n", 10, s);
  ASSERT_STREQ(buf, "\t[     Hello]\n");
  sut_sprintf(buf, " truncating:\n");
  ASSERT_STREQ(buf, " truncating:\n");
  sut_sprintf(buf, "\t%.4s\n", s);
  ASSERT_STREQ(buf, "\tHell\n");
  sut_sprintf(buf, "\t%.*s\n", 3, s);
  ASSERT_STREQ(buf, "\tHel\n");
  sut_sprintf(buf, "Characters:\t%c %%\n", 'A');
  ASSERT_STREQ(buf, "Characters:\tA %\n");
  sut_sprintf(buf, "Integers:\n");
  ASSERT_STREQ(buf, "Integers:\n");
  sut_sprintf(buf, "\tDecimal:\t%i %d %.6i %i %.0i %+i %i\n", 1, 2, 3, 0, 0, 4,
              -4);
  ASSERT_STREQ(buf, "\tDecimal:\t1 2 000003 0  +4 -4\n");
  sut_sprintf(buf, "\tHexadecimal:\t%x %x %X %#x\n", 5, 10, 10, 6);
  ASSERT_STREQ(buf, "\tHexadecimal:\t5 a A 0x6\n");
  sut_sprintf(buf, "\tOctal:\t\t%o %#o %#o\n", 10, 10, 4);
  ASSERT_STREQ(buf, "\tOctal:\t\t12 012 04\n");
  sut_sprintf(buf, "Floating-point:\n");
  ASSERT_STREQ(buf, "Floating-point:\n");
  sut_sprintf(buf, "\tPadding:\t%05.2f %.2f %5.2f\n", 1.5, 1.5, 1.5);
  ASSERT_STREQ(buf, "\tPadding:\t01.50 1.50  1.50\n");
  sut_sprintf(buf, "\tScientific:\t%E %e\n", 1.5, 1.5);
  ASSERT_STREQ(buf, "\tScientific:\t1.500000E+00 1.500000e+00\n");
  sut_sprintf(buf, "\tHexadecimal:\t%a %A\n", 1.5, 1.5);
  ASSERT_STREQ(buf, "\tHexadecimal:\t0x1.8p+0 0X1.8P+0\n");
  //   sut_sprintf(buf, "\tSpecial values:\t0/0=%g 1/0=%g\n", 0.0 / 0.0, 1.0 /
  //   0.0);
  //   ASSERT_STREQ(buf, "\tSpecial values:\t0/0=-nan 1/0=inf\n");
  sut_sprintf(buf, "Fixed-width types:\n");
  ASSERT_STREQ(buf, "Fixed-width types:\n");
  sut_sprintf(buf, "\tLargest 32-bit value is %" PRIu32 " or %#" PRIx32 "\n",
              UINT32_MAX, UINT32_MAX);
  ASSERT_STREQ(buf, "\tLargest 32-bit value is 4294967295 or 0xffffffff\n");
}

UTEST(sprintf, align_text_ps_like) {
  char buf[256];
  int len = 0;
  len += sut_sprintf(buf, "%*s", 7, "PID");
  ASSERT_STREQ("    PID", buf);
  len += sut_sprintf(buf + len, " %*s", -8, "TTY");
  ASSERT_STREQ("    PID TTY     ", buf);
  len += sut_sprintf(buf + len, " %*s", 8, "TIME");
  ASSERT_STREQ("    PID TTY          TIME", buf);
  len += sut_sprintf(buf + len, " %*s", -15, "CMD");
  ASSERT_STREQ("    PID TTY          TIME CMD            ", buf);

  buf[0] = '1';
  buf[1] = '\0';
  sut_sprintf(buf + 1, "%*s", 5, "");
  ASSERT_STREQ("1     ", buf);
  len = 0;
  len += sut_sprintf(buf, "%*.*s", 2, 2, "1");
  ASSERT_STREQ(" 1", buf);
  len += sut_sprintf(buf + len, "%*.*s", -8, 8, "?");
  ASSERT_STREQ(" 1?       ", buf);
  len += sut_sprintf(buf + len, "%*.*s", 8, 8, "00:00:00");
  ASSERT_STREQ(" 1?       00:00:00", buf);
  len += sut_sprintf(buf + len, "%*.*s", -1, 59, "stub");
  ASSERT_STREQ(" 1?       00:00:00stub", buf);

  // sut_sprintf(buf, "[%-10s]", "abc");
  // ASSERT_STREQ(buf, "[abc       ]");

  // sut_sprintf(buf, "[%5d]", 42);
  // ASSERT_STREQ(buf, "[   42]");

  // sut_sprintf(buf, "[%-5d]", 42);
  // ASSERT_STREQ(buf, "[42   ]");
}
