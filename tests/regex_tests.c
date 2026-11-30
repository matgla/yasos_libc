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

/*
 * regcomp / regexec / regerror / regfree (regex.yc).
 *
 * Every case says the answer POSIX gives -- whether the expression compiles,
 * whether it matches, where the match and each subexpression start and end --
 * so the suite runs on QEMU against the SUT alone.  sed, grep, expr, awk and
 * an autoconf `configure` all sit on these functions: most cases are the kinds
 * of expressions they write.
 *
 * The expectations were checked against glibc: build this file on the host
 * with -DREGEX_TESTS_AGAINST_HOST (and utest's main), and it tests the host's
 * regex instead.  Cases glibc answers differently (yasos extensions, limits)
 * are left out there, each with the reason.
 */

#include "utest.h"

#include <stddef.h>
#include <string.h>

#ifdef REGEX_TESTS_AGAINST_HOST

#include <regex.h>
#define sut_regcomp regcomp
#define sut_regexec regexec
#define sut_regfree regfree
#define sut_regerror regerror
static void use_host_memory(void) {}

#else

#include "../include/regex.h"
#include "serve_memory.h"

int sut_regcomp(regex_t *preg, const char *regex, int cflags);
int sut_regexec(const regex_t *preg, const char *string, size_t nmatch, regmatch_t *pmatch, int eflags);
void sut_regfree(regex_t *preg);
size_t sut_regerror(int errcode, const regex_t *preg, char *errbuf, size_t errbuf_size);

/* regcomp allocates with the SUT's malloc, which maps its memory: serve the
 * memory syscalls from the host. */
static void memory_syscalls(int number, const void *args, syscall_result *result) {
  if (!serve_memory(number, args, result)) {
    result->err = 0;
    result->result = 0;
  }
}

static void use_host_memory(void) {
  RESET_FAKE(trigger_supervisor_call);
  trigger_supervisor_call_fake.custom_fake = memory_syscalls;
}

#endif

#define BRE 0
#define ERE REG_EXTENDED

/* the spans of the last search() */
static regmatch_t m[10];

/* Compiles RE with CFLAGS: regcomp's answer, the expression freed again. */
static int compile(const char *re, int cflags) {
  regex_t r;
  use_host_memory();
  int rc = sut_regcomp(&r, re, cflags);
  if (rc == 0)
    sut_regfree(&r);
  return rc;
}

/* Compiles RE, runs it on S and frees it: regexec's answer (0 or
 * REG_NOMATCH), with every span in `m`, or regcomp's error (>= 2). */
static int search(const char *re, int cflags, const char *s, int eflags) {
  regex_t r;
  use_host_memory();
  for (size_t i = 0; i < sizeof(m) / sizeof(m[0]); i++)
    m[i].rm_so = m[i].rm_eo = -7; /* neither a span nor "no span" */
  int rc = sut_regcomp(&r, re, cflags);
  if (rc != 0)
    return rc;
  rc = sut_regexec(&r, s, sizeof(m) / sizeof(m[0]), m, eflags);
  sut_regfree(&r);
  return rc;
}

/* The number of subexpressions RE has (re_nsub), or -1 when it does not
 * compile. */
static long subexpressions(const char *re, int cflags) {
  regex_t r;
  use_host_memory();
  if (sut_regcomp(&r, re, cflags) != 0)
    return -1;
  long n = (long)r.re_nsub;
  sut_regfree(&r);
  return n;
}

#define ASSERT_SPAN(k, so, eo)                                                                     \
  do {                                                                                             \
    ASSERT_EQ((long)(so), (long)m[k].rm_so);                                                       \
    ASSERT_EQ((long)(eo), (long)m[k].rm_eo);                                                       \
  } while (0)

/* ---- the match itself ------------------------------------------------------ */

UTEST(regex, a_literal_matches_where_it_first_occurs) {
  ASSERT_EQ(0, search("b", BRE, "abcb", 0));
  ASSERT_SPAN(0, 1, 2);
  ASSERT_EQ(0, search("cb", ERE, "abcb", 0));
  ASSERT_SPAN(0, 2, 4);
  ASSERT_EQ(REG_NOMATCH, search("x", BRE, "abcb", 0));
  ASSERT_EQ(REG_NOMATCH, search("abcd", ERE, "abc", 0));
}

UTEST(regex, the_empty_expression_matches_at_the_start) {
  ASSERT_EQ(0, search("", BRE, "abc", 0));
  ASSERT_SPAN(0, 0, 0);
  ASSERT_EQ(0, search("", ERE, "", 0));
  ASSERT_SPAN(0, 0, 0);
}

UTEST(regex, the_leftmost_match_wins_even_when_empty) {
  /* "a*" matches the empty string at 0 before the a's at 1 */
  ASSERT_EQ(0, search("a*", BRE, "baaa", 0));
  ASSERT_SPAN(0, 0, 0);
  ASSERT_EQ(0, search("a+", ERE, "baaa", 0));
  ASSERT_SPAN(0, 1, 4);
}

UTEST(regex, of_the_leftmost_matches_the_longest_wins) {
  ASSERT_EQ(0, search("x*", BRE, "xx", 0));
  ASSERT_SPAN(0, 0, 2);
  /* not the first alternative: the longest */
  ASSERT_EQ(0, search("a|ab|abc", ERE, "abcd", 0));
  ASSERT_SPAN(0, 0, 3);
  ASSERT_EQ(0, search("(a|ab)(c|bcd)", ERE, "abcd", 0));
  ASSERT_SPAN(0, 0, 4);
  /* a shorter way to an earlier end does not win over a later end */
  ASSERT_EQ(0, search("ab|abcd|abc", ERE, "abcde", 0));
  ASSERT_SPAN(0, 0, 4);
}

UTEST(regex, the_dot_matches_any_character) {
  ASSERT_EQ(0, search("a.c", BRE, "xabcx", 0));
  ASSERT_SPAN(0, 1, 4);
  ASSERT_EQ(0, search("a.c", ERE, "a\nc", 0));
  ASSERT_EQ(REG_NOMATCH, search("a.c", ERE, "ac", 0));
  ASSERT_EQ(0, search(".*", BRE, "any thing", 0));
  ASSERT_SPAN(0, 0, 9);
}

UTEST(regex, a_failing_search_over_nested_stars_ends_quickly) {
  /* a backtracking matcher takes 2^n steps here */
  char s[64];
  memset(s, 'a', sizeof(s) - 1);
  s[sizeof(s) - 1] = '\0';
  ASSERT_EQ(REG_NOMATCH, search("(a*)*b", ERE, s, 0));
  ASSERT_EQ(REG_NOMATCH, search("\\(a*\\)*b", BRE, s, 0));
  ASSERT_EQ(REG_NOMATCH, search("(a|aa)+$x", ERE, s, 0));
}

UTEST(regex, a_long_subject_is_searched) {
  static char s[4001];
  memset(s, 'y', sizeof(s) - 1);
  s[sizeof(s) - 2] = 'x';
  s[sizeof(s) - 1] = '\0';
  ASSERT_EQ(0, search(".*x$", BRE, s, 0));
  ASSERT_SPAN(0, 0, 4000);
  ASSERT_EQ(0, search("[^y]", BRE, s, 0));
  ASSERT_SPAN(0, 3999, 4000);
}

/* ---- basic expressions (BRE) ----------------------------------------------- */

UTEST(regex, bre_groups_are_backslash_parentheses) {
  ASSERT_EQ(0, search("\\(a\\)\\(b*\\)c", BRE, "xabbc", 0));
  ASSERT_SPAN(0, 1, 5);
  ASSERT_SPAN(1, 1, 2);
  ASSERT_SPAN(2, 2, 4);
  /* expr "X$x" : 'X\(.*\)' */
  ASSERT_EQ(0, search("^X\\(.*\\)", BRE, "X/usr/lib", 0));
  ASSERT_SPAN(1, 1, 9);
}

UTEST(regex, bre_plain_parentheses_braces_plus_and_bar_are_literal) {
  ASSERT_EQ(0, search("(a)", BRE, "x(a)", 0));
  ASSERT_SPAN(0, 1, 4);
  ASSERT_EQ(REG_NOMATCH, search("(a)", BRE, "a", 0));
  ASSERT_EQ(0, search("a+", BRE, "aa+", 0));
  ASSERT_SPAN(0, 1, 3);
  ASSERT_EQ(0, search("a|b", BRE, "a|b", 0));
  ASSERT_EQ(REG_NOMATCH, search("a|b", BRE, "b", 0));
  ASSERT_EQ(0, search("a{2}", BRE, "a{2}", 0));
  ASSERT_EQ(0, search("a?", BRE, "a?", 0));
  ASSERT_SPAN(0, 0, 2);
}

UTEST(regex, bre_intervals_are_backslash_braces) {
  ASSERT_EQ(0, search("a\\{2,3\\}", BRE, "aaaa", 0));
  ASSERT_SPAN(0, 0, 3);
  ASSERT_EQ(0, search("a\\{2\\}", BRE, "baaa", 0));
  ASSERT_SPAN(0, 1, 3);
  ASSERT_EQ(0, search("a\\{2,\\}", BRE, "aaaaa", 0));
  ASSERT_SPAN(0, 0, 5);
  ASSERT_EQ(REG_NOMATCH, search("a\\{2\\}", BRE, "aba", 0));
  ASSERT_EQ(0, search("ba\\{0\\}c", BRE, "bc", 0));
}

UTEST(regex, bre_gnu_plus_question_and_bar) {
  /* GNU extensions every libc sed relies on accepts */
  ASSERT_EQ(0, search("ba\\+", BRE, "xbaaa", 0));
  ASSERT_SPAN(0, 1, 5);
  ASSERT_EQ(REG_NOMATCH, search("ba\\+", BRE, "b", 0));
  ASSERT_EQ(0, search("ab\\?c", BRE, "ac", 0));
  ASSERT_EQ(0, search("ab\\?c", BRE, "abc", 0));
  ASSERT_EQ(REG_NOMATCH, search("ab\\?c", BRE, "abbc", 0));
  ASSERT_EQ(0, search("cat\\|dog", BRE, "hotdog", 0));
  ASSERT_SPAN(0, 3, 6);
}

UTEST(regex, bre_star_at_the_start_is_literal) {
  ASSERT_EQ(0, search("*a", BRE, "x*a", 0));
  ASSERT_SPAN(0, 1, 3);
  ASSERT_EQ(0, search("^*", BRE, "*x", 0));
  ASSERT_SPAN(0, 0, 1);
  ASSERT_EQ(0, search("\\(*a\\)", BRE, "*a", 0));
  ASSERT_SPAN(1, 0, 2);
}

UTEST(regex, bre_anchors_only_at_the_ends) {
  ASSERT_EQ(0, search("a^b", BRE, "a^b", 0));
  ASSERT_EQ(0, search("a$b", BRE, "a$b", 0));
  ASSERT_EQ(0, search("^ab$", BRE, "ab", 0));
  ASSERT_EQ(REG_NOMATCH, search("^ab$", BRE, "abc", 0));
  ASSERT_EQ(REG_NOMATCH, search("^ab$", BRE, "cab", 0));
  /* ^ and $ next to a group's parentheses are anchors */
  ASSERT_EQ(0, search("\\(^a\\)", BRE, "ab", 0));
  ASSERT_EQ(REG_NOMATCH, search("\\(^a\\)", BRE, "ba", 0));
  ASSERT_EQ(0, search("\\(a$\\)", BRE, "ba", 0));
  ASSERT_EQ(REG_NOMATCH, search("\\(a$\\)", BRE, "ab", 0));
}

UTEST(regex, bre_back_references) {
  ASSERT_EQ(0, search("\\(.\\)\\1", BRE, "abccd", 0));
  ASSERT_SPAN(0, 2, 4);
  ASSERT_SPAN(1, 2, 3);
  ASSERT_EQ(REG_NOMATCH, search("\\(.\\)\\1", BRE, "abcd", 0));
  ASSERT_EQ(0, search("^\\(.*\\)-\\1$", BRE, "abc-abc", 0));
  ASSERT_SPAN(1, 0, 3);
  ASSERT_EQ(REG_NOMATCH, search("^\\(.*\\)-\\1$", BRE, "abc-abd", 0));
  /* the reference takes what the group took, however long */
  ASSERT_EQ(0, search("\\(a*\\)b\\1", BRE, "aabaa", 0));
  ASSERT_SPAN(0, 0, 5);
  ASSERT_SPAN(1, 0, 2);
}

UTEST(regex, escaped_specials_are_literal) {
  ASSERT_EQ(0, search("a\\.c", BRE, "abc a.c", 0));
  ASSERT_SPAN(0, 4, 7);
  ASSERT_EQ(0, search("\\$5", BRE, "cost $5", 0));
  ASSERT_SPAN(0, 5, 7);
  ASSERT_EQ(0, search("\\[x\\]", BRE, "[x]", 0));
  ASSERT_EQ(0, search("a\\*", BRE, "aa*", 0));
  ASSERT_SPAN(0, 1, 3);
  ASSERT_EQ(0, search("\\(a\\)\\+", ERE, "(a)+", 0));
  ASSERT_EQ(0, search("a\\|b", ERE, "a|b", 0));
  ASSERT_EQ(0, search("\\^\\\\", ERE, "x^\\", 0));
  ASSERT_SPAN(0, 1, 3);
}

/* ---- extended expressions (ERE) -------------------------------------------- */

UTEST(regex, ere_groups_and_repetition) {
  ASSERT_EQ(0, search("(a)(b*)c", ERE, "abbc", 0));
  ASSERT_SPAN(1, 0, 1);
  ASSERT_SPAN(2, 1, 3);
  ASSERT_EQ(0, search("ab?c", ERE, "ac", 0));
  ASSERT_EQ(0, search("(ab)+", ERE, "xababa", 0));
  ASSERT_SPAN(0, 1, 5);
  ASSERT_SPAN(1, 3, 5);
  ASSERT_EQ(0, search("a{2,3}", ERE, "aaaa", 0));
  ASSERT_SPAN(0, 0, 3);
  ASSERT_EQ(0, search("(ab){2}", ERE, "abababx", 0));
  ASSERT_SPAN(0, 0, 4);
  ASSERT_SPAN(1, 2, 4);
  /* repetitions of repetitions */
  ASSERT_EQ(0, search("(a+)+", ERE, "aaa", 0));
  ASSERT_SPAN(0, 0, 3);
  ASSERT_EQ(0, search("a**", ERE, "aa", 0));
  ASSERT_SPAN(0, 0, 2);
}

UTEST(regex, ere_alternation) {
  ASSERT_EQ(0, search("cat|dog", ERE, "hotdog", 0));
  ASSERT_SPAN(0, 3, 6);
  ASSERT_EQ(0, search("x(a|b)y", ERE, "xby", 0));
  ASSERT_SPAN(1, 1, 2);
  ASSERT_EQ(0, search("^(GET|POST) ", ERE, "POST /", 0));
  ASSERT_SPAN(1, 0, 4);
  ASSERT_EQ(REG_NOMATCH, search("^(GET|POST) ", ERE, "PUT /", 0));
}

UTEST(regex, ere_anchors_anywhere) {
  ASSERT_EQ(0, search("a|^b", ERE, "b", 0));
  ASSERT_EQ(REG_NOMATCH, search("x|^b", ERE, "cb", 0));
  ASSERT_EQ(0, search("(^a|b)c", ERE, "ac", 0));
  ASSERT_EQ(REG_NOMATCH, search("(^a|b)c", ERE, "xac", 0));
  ASSERT_EQ(0, search("a$|b", ERE, "xa", 0));
  ASSERT_EQ(0, search("^$", ERE, "", 0));
  ASSERT_EQ(REG_NOMATCH, search("^$", ERE, "x", 0));
}

UTEST(regex, ere_empty_group) {
  ASSERT_EQ(0, search("()", ERE, "x", 0));
  ASSERT_SPAN(0, 0, 0);
  ASSERT_SPAN(1, 0, 0);
  ASSERT_EQ(0, search("a()b", ERE, "ab", 0));
  ASSERT_SPAN(1, 1, 1);
}

UTEST(regex, ere_back_references) {
  /* POSIX leaves \N in an ERE undefined; glibc and yasos take it as in a BRE */
  ASSERT_EQ(0, search("(a|b)\\1", ERE, "xabba", 0));
  ASSERT_SPAN(0, 2, 4);
  ASSERT_SPAN(1, 2, 3);
}

/* ---- subexpressions -------------------------------------------------------- */

UTEST(regex, subexpressions_are_numbered_by_their_opening_parenthesis) {
  ASSERT_EQ(3, subexpressions("((a)(b))", ERE));
  ASSERT_EQ(0, search("((a)(b))", ERE, "ab", 0));
  ASSERT_SPAN(1, 0, 2);
  ASSERT_SPAN(2, 0, 1);
  ASSERT_SPAN(3, 1, 2);
  ASSERT_EQ(2, subexpressions("\\(a\\)\\(b\\)", BRE));
  ASSERT_EQ(0, subexpressions("(a)", BRE));
  ASSERT_EQ(0, subexpressions("abc", ERE));
}

UTEST(regex, unused_slots_and_groups_left_out_say_minus_one) {
  ASSERT_EQ(0, search("(a)|b", ERE, "b", 0));
  ASSERT_SPAN(0, 0, 1);
  ASSERT_SPAN(1, -1, -1);
  /* past re_nsub */
  ASSERT_SPAN(2, -1, -1);
  ASSERT_SPAN(9, -1, -1);
  ASSERT_EQ(0, search("(a)?b", ERE, "b", 0));
  ASSERT_SPAN(1, -1, -1);
}

UTEST(regex, a_repeated_group_reports_its_last_iteration) {
  ASSERT_EQ(0, search("(a|b)*", ERE, "abba", 0));
  ASSERT_SPAN(0, 0, 4);
  ASSERT_SPAN(1, 3, 4);
  ASSERT_EQ(0, search("\\([0-9]\\)*x", BRE, "123x", 0));
  ASSERT_SPAN(1, 2, 3);
}

UTEST(regex, each_subexpression_from_the_left_takes_the_longest) {
  ASSERT_EQ(0, search("(a*)(a*)", ERE, "aa", 0));
  ASSERT_SPAN(1, 0, 2);
  ASSERT_SPAN(2, 2, 2);
  ASSERT_EQ(0, search("(ab|a)(bc|c)", ERE, "abc", 0));
  ASSERT_SPAN(1, 0, 2);
  ASSERT_SPAN(2, 2, 3);
#ifndef REGEX_TESTS_AGAINST_HOST
  /* glibc takes the first alternative here, (0,1)(1,3): not POSIX's answer */
  ASSERT_EQ(0, search("(a|ab)(bc|c)", ERE, "abc", 0));
  ASSERT_SPAN(1, 0, 2);
  ASSERT_SPAN(2, 2, 3);
#endif
  ASSERT_EQ(0, search("\\(.*\\)/\\(.*\\)", BRE, "a/b/c", 0));
  ASSERT_SPAN(1, 0, 3);
  ASSERT_SPAN(2, 4, 5);
}

UTEST(regex, parts_before_a_subexpression_take_the_longest_first) {
  /* not only subexpressions: every repetition, left to right */
  ASSERT_EQ(0, search("^ *\\(.*\\)$", BRE, "  ab", 0));
  ASSERT_SPAN(1, 2, 4);
  ASSERT_EQ(0, search("[ab]*[ab](.*a*)$", ERE, "aab", 0));
  ASSERT_SPAN(1, 3, 3);
  ASSERT_EQ(0, search("x*(x*)y", ERE, "xxy", 0));
  ASSERT_SPAN(1, 2, 2);
}

UTEST(regex, a_repetition_takes_its_first_iteration_longest) {
  ASSERT_EQ(0, search("\\(.*a\\)*", BRE, "xabxax", 0));
  ASSERT_SPAN(0, 0, 5);
  ASSERT_SPAN(1, 0, 5);
  ASSERT_EQ(0, search("a?([^a]?b[^a])*", ERE, "bbbbb", 0));
  ASSERT_SPAN(1, 3, 5);
}

UTEST(regex, an_empty_iteration_still_sets_its_group) {
  ASSERT_EQ(0, search("(b*)*[^a]", ERE, "xa", 0));
  ASSERT_SPAN(1, 0, 0);
  ASSERT_EQ(0, search("a?((ba)?)?$", ERE, "b", 0));
  ASSERT_SPAN(1, 1, 1);
  /* and a back-reference to it matches the empty string */
  ASSERT_EQ(0, search("^(.?)*\\1x*", ERE, "xxbaxba", 0));
  ASSERT_SPAN(0, 0, 7);
  ASSERT_EQ(0, search("^(.?)*\\1", ERE, "", 0));
}

/* ---- bracket expressions --------------------------------------------------- */

UTEST(regex, a_bracket_matches_one_listed_character) {
  ASSERT_EQ(0, search("[abc]", BRE, "xxb", 0));
  ASSERT_SPAN(0, 2, 3);
  ASSERT_EQ(0, search("[a-c]x", ERE, "dxbx", 0));
  ASSERT_SPAN(0, 2, 4);
  ASSERT_EQ(0, search("[^/]*$", BRE, "path/to/file", 0));
  ASSERT_SPAN(0, 8, 12);
  ASSERT_EQ(0, search("[0-9a-fA-F]*", ERE, "Cafe12z", 0));
  ASSERT_SPAN(0, 0, 6);
}

UTEST(regex, a_closing_bracket_first_and_a_dash_at_an_end_are_members) {
  ASSERT_EQ(0, search("[]a]", BRE, "x]", 0));
  ASSERT_SPAN(0, 1, 2);
  ASSERT_EQ(0, search("[^]a]", BRE, "]ab", 0));
  ASSERT_SPAN(0, 2, 3);
  ASSERT_EQ(0, search("[a-]", BRE, "x-", 0));
  ASSERT_EQ(0, search("[-a]", BRE, "x-", 0));
  ASSERT_EQ(0, search("[%--]", BRE, "+", 0)); /* the range '%' to '-' */
}

UTEST(regex, a_backslash_in_a_bracket_is_literal) {
  ASSERT_EQ(0, search("[\\]", BRE, "a\\", 0));
  ASSERT_SPAN(0, 1, 2);
  ASSERT_EQ(0, search("[\\n]", ERE, "n", 0));
}

UTEST(regex, character_classes) {
  ASSERT_EQ(0, search("[[:alpha:]][[:alnum:]_]*", BRE, "1 foo_bar1 baz", 0));
  ASSERT_SPAN(0, 2, 10);
  ASSERT_EQ(0, search("[[:digit:]]+", ERE, "ab123c", 0));
  ASSERT_SPAN(0, 2, 5);
  ASSERT_EQ(0, search("[[:space:][:punct:]]", ERE, "ab,c", 0));
  ASSERT_SPAN(0, 2, 3);
  ASSERT_EQ(0, search("[^[:upper:]]", ERE, "ABc", 0));
  ASSERT_SPAN(0, 2, 3);
  ASSERT_EQ(0, search("[[:xdigit:][:blank:][:cntrl:][:graph:][:lower:][:print:]]", ERE, "z", 0));
}

UTEST(regex, collating_symbols_and_equivalence_classes_of_one_character) {
  ASSERT_EQ(0, search("[[.-.]a]", BRE, "x-", 0));
  ASSERT_SPAN(0, 1, 2);
  ASSERT_EQ(0, search("[[=a=]]", BRE, "ba", 0));
  ASSERT_SPAN(0, 1, 2);
  ASSERT_EQ(0, search("[[.a.]-c]", BRE, "b", 0));
}

/* ---- GNU escapes ------------------------------------------------------------ */

UTEST(regex, word_boundaries) {
  ASSERT_EQ(0, search("\\<is\\>", BRE, "this is", 0));
  ASSERT_SPAN(0, 5, 7);
  ASSERT_EQ(0, search("\\bis\\b", ERE, "this is", 0));
  ASSERT_SPAN(0, 5, 7);
  ASSERT_EQ(0, search("\\Bis", ERE, "is this", 0));
  ASSERT_SPAN(0, 5, 7);
  ASSERT_EQ(REG_NOMATCH, search("\\<his", ERE, "this", 0));
}

UTEST(regex, class_escapes) {
  ASSERT_EQ(0, search("\\w+", ERE, "  ab_1 ", 0));
  ASSERT_SPAN(0, 2, 6);
  ASSERT_EQ(0, search("\\W", ERE, "ab-c", 0));
  ASSERT_SPAN(0, 2, 3);
  ASSERT_EQ(0, search("a\\s*b", ERE, "a \t b", 0));
  ASSERT_SPAN(0, 0, 5);
  ASSERT_EQ(0, search("\\S+", ERE, "  xy ", 0));
  ASSERT_SPAN(0, 2, 4);
}

#ifndef REGEX_TESTS_AGAINST_HOST
UTEST(regex, digit_and_control_escapes) {
  /* musl's (TRE's) escapes, kept; glibc takes \d for a 'd' and \t for a 't' */
  ASSERT_EQ(0, search("\\d+", ERE, "ab123c", 0));
  ASSERT_SPAN(0, 2, 5);
  ASSERT_EQ(0, search("\\D", ERE, "12a", 0));
  ASSERT_SPAN(0, 2, 3);
  ASSERT_EQ(0, search("a\\tb", ERE, "a\tb", 0));
  ASSERT_EQ(0, search("\\x41", ERE, "zA", 0));
  ASSERT_SPAN(0, 1, 2);
}
#endif

/* ---- flags -------------------------------------------------------------------- */

UTEST(regex, icase) {
  ASSERT_EQ(0, search("abc", BRE | REG_ICASE, "xAbC", 0));
  ASSERT_SPAN(0, 1, 4);
  ASSERT_EQ(0, search("[a-c]+", ERE | REG_ICASE, "xBCa", 0));
  ASSERT_SPAN(0, 1, 4);
  ASSERT_EQ(0, search("[^a]", ERE | REG_ICASE, "aAb", 0));
  ASSERT_SPAN(0, 2, 3);
  ASSERT_EQ(0, search("[[:upper:]]", ERE | REG_ICASE, "a", 0));
  ASSERT_EQ(0, search("\\(a\\)\\1", BRE | REG_ICASE, "aA", 0));
  ASSERT_EQ(REG_NOMATCH, search("abc", BRE, "xAbC", 0));
}

UTEST(regex, without_newline_flag_a_newline_is_an_ordinary_character) {
  ASSERT_EQ(REG_NOMATCH, search("^b", BRE, "a\nb", 0));
  ASSERT_EQ(REG_NOMATCH, search("a$", BRE, "a\nb", 0));
  ASSERT_EQ(0, search("a.b", BRE, "a\nb", 0));
  ASSERT_EQ(0, search("a[^x]b", BRE, "a\nb", 0));
}

UTEST(regex, newline_flag) {
  ASSERT_EQ(0, search("^b", BRE | REG_NEWLINE, "a\nb", 0));
  ASSERT_SPAN(0, 2, 3);
  ASSERT_EQ(0, search("a$", BRE | REG_NEWLINE, "a\nb", 0));
  ASSERT_SPAN(0, 0, 1);
  ASSERT_EQ(REG_NOMATCH, search("a.b", BRE | REG_NEWLINE, "a\nb", 0));
  ASSERT_EQ(REG_NOMATCH, search("a[^x]b", BRE | REG_NEWLINE, "a\nb", 0));
  /* a newline written in a bracket still matches one */
  ASSERT_EQ(0, search("a[\n]b", BRE | REG_NEWLINE, "a\nb", 0));
  ASSERT_EQ(0, search("^$", ERE | REG_NEWLINE, "a\n\nb", 0));
  ASSERT_SPAN(0, 2, 2);
}

UTEST(regex, notbol_and_noteol) {
  ASSERT_EQ(REG_NOMATCH, search("^b", BRE, "b", REG_NOTBOL));
  ASSERT_EQ(0, search("b", BRE, "b", REG_NOTBOL));
  ASSERT_EQ(REG_NOMATCH, search("b$", BRE, "b", REG_NOTEOL));
  ASSERT_EQ(REG_NOMATCH, search("^$", ERE, "", REG_NOTBOL));
  /* the start of a later line is still one */
  ASSERT_EQ(0, search("^b", BRE | REG_NEWLINE, "b\nb", REG_NOTBOL));
  ASSERT_SPAN(0, 2, 3);
  ASSERT_EQ(0, search("b$", BRE | REG_NEWLINE, "b\nb", REG_NOTEOL));
  ASSERT_SPAN(0, 0, 1);
}

UTEST(regex, nosub_reports_only_whether_it_matched) {
  regex_t r;
  use_host_memory();
  ASSERT_EQ(0, sut_regcomp(&r, "x", REG_NOSUB));
  ASSERT_EQ(0, sut_regexec(&r, "axb", 0, NULL, 0));
  ASSERT_EQ(REG_NOMATCH, sut_regexec(&r, "ab", 0, NULL, 0));
  sut_regfree(&r);
}

UTEST(regex, no_slots_asked_for) {
  regex_t r;
  use_host_memory();
  ASSERT_EQ(0, sut_regcomp(&r, "(a)(b)", ERE));
  ASSERT_EQ(0, sut_regexec(&r, "xab", 0, NULL, 0));
  regmatch_t one[1];
  ASSERT_EQ(0, sut_regexec(&r, "xab", 1, one, 0));
  ASSERT_EQ(1, (long)one[0].rm_so);
  ASSERT_EQ(3, (long)one[0].rm_eo);
  sut_regfree(&r);
}

UTEST(regex, one_compiled_expression_serves_many_searches) {
  regex_t r;
  regmatch_t s[2];
  use_host_memory();
  ASSERT_EQ(0, sut_regcomp(&r, "\\([a-z]*\\)=", BRE));
  ASSERT_EQ(0, sut_regexec(&r, "key=value", 2, s, 0));
  ASSERT_EQ(3, (long)s[1].rm_eo);
  ASSERT_EQ(REG_NOMATCH, sut_regexec(&r, "novalue", 2, s, 0));
  ASSERT_EQ(0, sut_regexec(&r, "x; ab=", 2, s, 0));
  ASSERT_EQ(3, (long)s[1].rm_so);
  ASSERT_EQ(5, (long)s[1].rm_eo);
  sut_regfree(&r);
}

/* ---- errors ------------------------------------------------------------------ */

UTEST(regex, unbalanced_parentheses) {
  ASSERT_EQ(REG_EPAREN, compile("a\\(", BRE));
  ASSERT_EQ(REG_EPAREN, compile("a\\)", BRE));
  ASSERT_EQ(REG_EPAREN, compile("(a", ERE));
  ASSERT_EQ(REG_EPAREN, compile("((a)", ERE));
}

UTEST(regex, unfinished_bracket) {
  ASSERT_EQ(REG_EBRACK, compile("[abc", BRE));
  ASSERT_EQ(REG_EBRACK, compile("[]", ERE));
  ASSERT_EQ(REG_EBRACK, compile("[[:alpha:]", ERE));
}

UTEST(regex, bad_class_and_range) {
  ASSERT_EQ(REG_ECTYPE, compile("[[:nope:]]", BRE));
  ASSERT_EQ(REG_ERANGE, compile("[z-a]", ERE));
}

UTEST(regex, trailing_backslash) {
  ASSERT_EQ(REG_EESCAPE, compile("a\\", BRE));
  ASSERT_EQ(REG_EESCAPE, compile("a\\", ERE));
}

UTEST(regex, bad_intervals) {
  ASSERT_EQ(REG_EBRACE, compile("a\\{1", BRE));
  ASSERT_EQ(REG_BADBR, compile("a\\{2,1\\}", BRE));
  ASSERT_EQ(REG_BADBR, compile("a{2,1}", ERE));
  ASSERT_EQ(REG_BADBR, compile("a\\{x\\}", BRE));
}

#ifndef REGEX_TESTS_AGAINST_HOST
UTEST(regex, an_interval_past_re_dup_max) {
  /* glibc's RE_DUP_MAX is 0x7fff; ours is POSIX's least, 255 */
  ASSERT_EQ(0, compile("a{255}", ERE));
  ASSERT_EQ(REG_BADBR, compile("a{256}", ERE));
}
#endif

UTEST(regex, a_reference_to_a_missing_group) {
  ASSERT_EQ(REG_ESUBREG, compile("a\\1", BRE));
  ASSERT_EQ(REG_ESUBREG, compile("\\(a\\)\\2", BRE));
}

UTEST(regex, a_repetition_of_nothing_in_an_ere) {
  ASSERT_EQ(REG_BADRPT, compile("*a", ERE));
  ASSERT_EQ(REG_BADRPT, compile("a|+b", ERE));
  ASSERT_EQ(REG_BADRPT, compile("(?a)", ERE));
}

UTEST(regex, error_messages) {
  regex_t r;
  char buf[64];
  use_host_memory();
  int rc = sut_regcomp(&r, "a\\(", BRE);
  ASSERT_EQ(REG_EPAREN, rc);
  /* the size the whole message needs, NUL included */
  size_t need = sut_regerror(rc, &r, buf, sizeof(buf));
  ASSERT_GT(need, (size_t)1);
  ASSERT_EQ(need, strlen(buf) + 1);
  /* every code has a message of its own */
  char other[64];
  ASSERT_GT(sut_regerror(REG_NOMATCH, NULL, other, sizeof(other)), (size_t)1);
  ASSERT_NE(0, strcmp(buf, other));
}

UTEST(regex, error_message_truncated_or_only_measured) {
  char full[64], small[4];
  size_t need = sut_regerror(REG_EBRACK, NULL, full, sizeof(full));
  ASSERT_GT(need, sizeof(small));
  /* a short buffer gets the start of it, terminated */
  ASSERT_EQ(need, sut_regerror(REG_EBRACK, NULL, small, sizeof(small)));
  ASSERT_EQ((size_t)3, strlen(small));
  ASSERT_EQ(0, strncmp(full, small, 3));
  /* no buffer at all: only the size */
  ASSERT_EQ(need, sut_regerror(REG_EBRACK, NULL, NULL, 0));
}
