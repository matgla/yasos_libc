// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// *printf formatting: Copyright (C) 2020 Marcel Rodrigues (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdarg.h>
#include <private/stdio/__file.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/_stdio.h>

#include <private/internal/__syscall.h>
#include <unistd.h>

#include <fcntl.h>

/* The standard streams allocate their buffers at first use (stdio_lazy_obuf,
 * and ic() in stdio/scanf.yc): most processes never touch stdin, and a program that
 * sets its own stdout buffer would have paid for this one too.
 * stderr's line buffer can be smaller — error lines are short, and it stays
 * block-buffered (see below), just with a lower line-length ceiling. */
#define STDERR_BUFSIZ 128
static FILE _stdin = {0, EOF};
static FILE _stdout = {1, EOF, .oown = STDIO_OBUF_LAZY};
/* stderr is LINE-buffered (osize = BUFSIZ), not unbuffered (osize = 1).
 * fputc() already flushes on '\n' or when the buffer fills, so diagnostics
 * still appear promptly, but a whole line is emitted in ONE block write()
 * instead of one write(fd,&c,1) syscall per character. The latter loses ~half
 * its bytes on this target (rapid single-byte writes outrun the console/FS
 * write path), which was scrambling every error message to every-other-char
 * (e.g. tcc's compile errors became unreadable). Block writes are reliable. */
static FILE _stderr = {2, EOF, .oown = STDIO_OBUF_LAZY};
FILE *stdin = &_stdin;
FILE *stdout = &_stdout;
FILE *stderr = &_stderr;

/* A stream fopen(), fdopen() or fmemopen() made: kept on a list, which is how
 * fflush(NULL) finds it.  FILE comes first, so a FILE * is its node. */
struct stdio_node {
  FILE file;
  struct stdio_node *next;
  int append; /* fmemopen "a": every write goes to the end */
};

static struct stdio_node *open_streams;
/* Between vfork and the child's exec or _exit the list is left alone: the child
 * runs on the parent's memory, and the parent's allocator takes back whatever
 * the child allocated (__malloc_vfork_restore). */
static int in_vfork_child;

static FILE *stdio_new_stream(void) {
  struct stdio_node *node = malloc(sizeof(*node));
  if (node == NULL)
    return NULL;
  memset(node, 0, sizeof(*node));
  return &node->file;
}

static void stdio_link_stream(FILE *fp) {
  struct stdio_node *node = (struct stdio_node *)fp;
  if (in_vfork_child)
    return;
  node->next = open_streams;
  open_streams = node;
}

static void stdio_unlink_stream(FILE *fp) {
  struct stdio_node **link;
  if (in_vfork_child)
    return;
  for (link = &open_streams; *link; link = &(*link)->next) {
    if (&(*link)->file == fp) {
      *link = (*link)->next;
      return;
    }
  }
}

/* fmemopen()'s streams: one buffer to read and write, and no descriptor.  Their
 * icur and olen are the one position, ilen is where the data ends and isize the
 * buffer's size. */
static int stdio_is_memory(const FILE *fp) {
  return fp->fd == -1 && fp->ibuf != NULL && fp->ibuf == fp->obuf;
}

static int stdio_parse_mode(const char *mode) {
  int flags;

  if (mode == NULL || *mode == '\0') {
    errno = EINVAL;
    return -1;
  }

  if (strchr(mode, '+'))
    flags = O_RDWR;
  else if (*mode == 'r')
    flags = O_RDONLY;
  else if (*mode == 'w' || *mode == 'a')
    flags = O_WRONLY;
  else {
    errno = EINVAL;
    return -1;
  }

  if (*mode != 'r')
    flags |= O_CREAT;
  if (*mode == 'w')
    flags |= O_TRUNC;
  if (*mode == 'a')
    flags |= O_APPEND;

  return flags;
}

static void stdio_reset_stream(FILE *fp) {
  fp->back = EOF;
  fp->ilen = 0;
  fp->olen = 0;
  fp->icur = 0;
  fp->ostat = 0;
  fp->istat = 0;
  fp->full = 0;
}

/* A standard stream's first write: give it its buffer. 0 leaves it unbuffered,
 * which still works, one write() per character. */
static int stdio_lazy_obuf(FILE *fp) {
  int size = fp == &_stderr ? STDERR_BUFSIZ : BUFSIZ;
  char *buf;

  if (fp->oown != STDIO_OBUF_LAZY)
    return 0;
  fp->oown = 0;
  buf = malloc(size);
  if (buf == NULL)
    return 0;
  fp->obuf = buf;
  fp->osize = size;
  fp->oown = 1;
  return 1;
}

/* Called in the parent, just before vfork. The child shares this heap and the
 * parent winds the pool back when it resumes (__malloc_vfork_restore), so a buffer
 * the child allocates gets handed out a second time. What a child most often does
 * before it execs is report that it could not: in a process that has not printed
 * an error yet, that first use of stderr would allocate. */
void __stdio_vfork_prepare(void) {
  stdio_lazy_obuf(&_stderr);
  in_vfork_child = 1;
}

/* The parent again. */
void __stdio_vfork_restore(void) {
  in_vfork_child = 0;
}

static int stdio_ensure_buffers(FILE *fp) {
  if (fp->ibuf == NULL) {
    fp->ibuf = malloc(BUFSIZ);
    if (fp->ibuf == NULL)
      return -1;
    fp->isize = BUFSIZ;
    fp->iown = 1;
  }

  if (fp->obuf == NULL) {
    fp->obuf = malloc(BUFSIZ);
    if (fp->obuf == NULL) {
      if (fp->iown && fp->ibuf != NULL) {
        free(fp->ibuf);
        fp->ibuf = NULL;
        fp->iown = 0;
        fp->isize = 0;
      }
      return -1;
    }
    fp->osize = BUFSIZ;
    fp->oown = 1;
  }

  return 0;
}

FILE *fopen(const char *path, const char *mode) {
  FILE *fp;
  int flags = stdio_parse_mode(mode);

  if (flags < 0)
    return NULL;

  fp = stdio_new_stream();
  if (fp == NULL)
    return NULL;
  fp->fd = open(path, flags, 0600);
  if (fp->fd < 0) {
    free(fp);
    return NULL;
  }
  if (stdio_ensure_buffers(fp) < 0) {
    close(fp->fd);
    free(fp);
    return NULL;
  }
  stdio_reset_stream(fp);
  stdio_link_stream(fp);
  return fp;
}

FILE *fdopen(int fd, const char *mode) {
  FILE *fp;
  int flags = stdio_parse_mode(mode);

  if (flags < 0)
    return NULL;

  fp = stdio_new_stream();
  if (fp == NULL)
    return NULL;
  if (fcntl(fd, F_GETFL) < 0) {
    free(fp);
    return NULL;
  }
  fp->fd = fd;
  if (stdio_ensure_buffers(fp) < 0) {
    free(fp);
    return NULL;
  }
  stdio_reset_stream(fp);
  stdio_link_stream(fp);
  return fp;
}

FILE *freopen(const char *path, const char *mode, FILE *fp) {
  int flags;
  int fd;

  if (fp == NULL) {
    errno = EINVAL;
    return NULL;
  }
  /* no mode change in place: what POSIX answers when it is not permitted */
  if (path == NULL) {
    errno = EBADF;
    return NULL;
  }

  flags = stdio_parse_mode(mode);
  if (flags < 0)
    return NULL;

  if (fflush(fp) == EOF)
    return NULL;

  if (fp->fd >= 0 && close(fp->fd) < 0) {
    fp->fd = -1;
    stdio_reset_stream(fp);
    return NULL;
  }

  fd = open(path, flags, 0600);
  if (fd < 0) {
    fp->fd = -1;
    stdio_reset_stream(fp);
    return NULL;
  }

  if (stdio_ensure_buffers(fp) < 0) {
    close(fd);
    fp->fd = -1;
    stdio_reset_stream(fp);
    return NULL;
  }

  fp->fd = fd;
  stdio_reset_stream(fp);
  return fp;
}

int fclose(FILE *fp) {
  int flushed = fflush(fp);
  /* a memory stream has no descriptor to close */
  int ret = stdio_is_memory(fp) ? 0 : close(fp->fd);
  if (flushed)
    ret = EOF;
  if (fp->iown)
    free(fp->ibuf);
  if (fp->oown)
    free(fp->obuf);
  /* fclose(stdout) is legal (and used by gcc-torture printf tests after
   * freopen): the standard streams are statics in this file, not heap
   * chunks — free(&_stdout) inserted .data into the allocator's free list
   * and corrupted it (HardFault on the next malloc/free walk).  Mark the
   * static stream closed instead of freeing it. */
  if (fp == stdin || fp == stdout || fp == stderr) {
    fp->fd = -1;
    fp->ibuf = NULL;
    fp->obuf = NULL;
    fp->iown = 0;
    fp->oown = 0;
    fp->isize = 0;
    fp->osize = 0;
    stdio_reset_stream(fp);
  } else {
    stdio_unlink_stream(fp);
    free(fp);
  }
  return ret;
}

int fflush(FILE *fp) {
  /* POSIX: fflush(NULL) flushes all open output streams.  Without this
   * check fp==NULL dereferenced address 0 — on this MMU-less target that
   * is the SSRAM alias of the kernel image, so fp->fd/obuf/olen read
   * kernel vector-table words and the "flush" became a wild multi-MB
   * write of the kernel image to the console (toybox xexit calls
   * fflush(0) after every builtin). Match exit()'s semantics and flush
   * the buffered standard streams. */
  if (fp == NULL) {
    int r = 0;
    if (fflush(stdout))
      r = EOF;
    if (fflush(stderr))
      r = EOF;
    for (struct stdio_node *node = open_streams; node; node = node->next) {
      if (fflush(&node->file))
        r = EOF;
    }
    return r;
  }
  if (fp->fd < 0 || fp->olen == 0)
    return 0;
  if (write(fp->fd, fp->obuf, fp->olen) != fp->olen) {
    fp->istat |= _FILE_ERR;
    return EOF;
  }
  fp->olen = 0;
  return 0;
}

int fputc(int c, FILE *fp) {
  if (stdio_is_memory(fp)) {
    if (((struct stdio_node *)fp)->append)
      fp->olen = fp->ilen;
    /* no room, or opened for reading: dropped, as for a string sink */
    if (fp->olen >= fp->osize)
      return c;
    fp->obuf[fp->olen++] = c;
    fp->ostat++;
    fp->icur = fp->olen;
    if (fp->olen > fp->ilen) {
      fp->ilen = fp->olen;
      if (fp->ilen < fp->isize)
        fp->obuf[fp->ilen] = '\0';
    }
    return c;
  }
  if (fp->osize == 0 && !stdio_lazy_obuf(fp)) {
    // String sinks (fd < 0) with no room — e.g. the vsnprintf(NULL, 0, ...)
    // length-measuring idiom — must only count (via vfprintf's return), never
    // touch a real fd.
    if (fp->fd < 0)
      return c;
    if (write(fp->fd, (char *)&c, 1) != 1) {
      fp->istat |= _FILE_ERR;
      return EOF;
    }
    return c;
  }
  if (fp->olen < fp->osize) {
    fp->obuf[fp->olen++] = c;
    fp->ostat++;
  }
  if ((c == '\n' && !fp->full) || fp->olen == fp->osize)
    if (fflush(fp))
      return EOF;
  return c;
}

int putchar(int c) {
  return fputc(c, stdout);
}

static int ostr(FILE *fp, char *s, int wid, int left, int max_len,
                char fill_character) {
  // Match glibc behaviour for printf("%s", NULL) instead of dereferencing a
  // null pointer (which faults once the MPU is active rather than silently
  // reading whatever 0x0 aliases on the target).
  if (s == NULL)
    s = "(null)";
  int str_len = strlen(s);
  str_len = str_len < max_len ? str_len : max_len;
  int fill = wid - str_len;
  if (fill < 0)
    fill = 0;
  int n = 0;
  if (max_len < INT_MAX - fill)
    max_len += fill;
  if (!left)
    while (n < fill) {
      fputc(fill_character, fp);
      ++n;
    }
  while (*s && n < max_len) {
    fputc((unsigned char)*s++, fp);
    ++n;
  }
  if (left)
    while (fill-- > 0) {
      fputc(fill_character, fp);
      ++n;
    }
  return n;
}

static int digits(unsigned long long n, int base) {
  int i;
  for (i = 0; n; i++)
    n /= base;
  return i ? i : 1;
}

static char *digs = "0123456789abcdef";
static char *digs_uc = "0123456789ABCDEF";

typedef union {
  double d;
  unsigned long long u;
} fmt_double_bits;

#define FMT_LEFT 0001   /* flag '-' */
#define FMT_PLUS 0002   /* flag '+' */
#define FMT_BLANK 0004  /* flag ' ' */
#define FMT_ALT 0010    /* flag '#' */
#define FMT_ZERO 0020   /* flag '0' */
#define FMT_SIGNED 0040 /* is the conversion signed? */
#define FMT_UCASE 0100  /* uppercase hex digits? */

/* A finite double in decimal, exact: base 1e9 digits, most significant first.
 * d[unit] holds the units, the words after it the fraction; d[first..end) are
 * the ones in use, everything outside is zero.  The longest value is a
 * subnormal: 1074 digits after the point, 120 words. */
#define FMT_WORD_DIGITS 9
#define FMT_BASE 1000000000u
#define FMT_WORDS 124
struct fmt_decimal {
  unsigned d[FMT_WORDS];
  int first;
  int end;
  int unit;
};

static const unsigned fmt_pow10[FMT_WORD_DIGITS + 1] = {
    1,      10,      100,      1000,      10000,
    100000, 1000000, 10000000, 100000000, FMT_BASE};

static void fmt_put(FILE *fp, int c, int count) {
  while (count-- > 0)
    fputc(c, fp);
}

/* m * 2^e, m < 2^53 */
static void fmt_decimal_set(struct fmt_decimal *x, unsigned long long m,
                            int e) {
  memset(x, 0, sizeof(*x));
  if (m == 0)
    e = 0;
  /* the fraction is as short as the value allows */
  while (e < 0 && !(m & 1)) {
    m >>= 1;
    ++e;
  }
  x->unit = e < 0 ? 2 : FMT_WORDS - 1;
  x->first = x->unit;
  x->end = x->unit + 1;
  x->d[x->unit] = (unsigned)(m % FMT_BASE);
  if (m >= FMT_BASE)
    x->d[--x->first] = (unsigned)(m / FMT_BASE);

  while (e > 0) {
    int shift = e < 29 ? e : 29;
    unsigned carry = 0;
    for (int i = x->end - 1; i >= x->first; --i) {
      unsigned long long v = ((unsigned long long)x->d[i] << shift) + carry;
      carry = (unsigned)(v / FMT_BASE);
      x->d[i] = (unsigned)(v - (unsigned long long)carry * FMT_BASE);
    }
    if (carry)
      x->d[--x->first] = carry;
    e -= shift;
  }
  /* 1e9 is 2^9 * 5^9: up to nine bits a pass leave no remainder */
  while (e < 0) {
    int shift = -e < 9 ? -e : 9;
    unsigned mask = (1u << shift) - 1;
    unsigned carry = 0;
    for (int i = x->first; i < x->end; ++i) {
      unsigned low = x->d[i] & mask;
      x->d[i] = (x->d[i] >> shift) + carry;
      carry = (FMT_BASE >> shift) * low;
    }
    if (carry)
      x->d[x->end++] = carry;
    while (x->first < x->end - 1 && x->d[x->first] == 0)
      ++x->first;
    e += shift;
  }
}

/* Digits are numbered from the top of d[]; this one is the units. */
static unsigned fmt_unit_digit(const struct fmt_decimal *x) {
  return (unsigned)x->unit * FMT_WORD_DIGITS + FMT_WORD_DIGITS - 1;
}

static int fmt_digit(const struct fmt_decimal *x, unsigned at) {
  unsigned word = at / FMT_WORD_DIGITS;
  if (word >= (unsigned)x->end)
    return 0;
  return x->d[word] / fmt_pow10[FMT_WORD_DIGITS - 1 - at % FMT_WORD_DIGITS] %
         10;
}

/* The first digit that is not zero, the units digit for a zero. */
static unsigned fmt_leading_digit(const struct fmt_decimal *x) {
  unsigned at = (unsigned)x->first * FMT_WORD_DIGITS;
  if (x->d[x->first] == 0)
    return fmt_unit_digit(x);
  while (fmt_digit(x, at) == 0)
    ++at;
  return at;
}

/* Drop digit AT and the ones after it: to nearest, a tie to the even digit. */
static void fmt_round(struct fmt_decimal *x, unsigned at) {
  int word = (int)(at / FMT_WORD_DIGITS);
  if (word >= x->end)
    return;
  unsigned scale = fmt_pow10[FMT_WORD_DIGITS - at % FMT_WORD_DIGITS];
  unsigned dropped = x->d[word] % scale;
  int up = dropped > scale / 2;
  if (dropped == scale / 2) {
    for (int i = word + 1; i < x->end && !up; ++i)
      up = x->d[i] != 0;
    if (!up)
      up = fmt_digit(x, at - 1) & 1;
  }
  x->d[word] -= dropped;
  x->end = word + 1;
  if (up) {
    x->d[word] += scale;
    while (x->d[word] >= FMT_BASE) {
      x->d[word--] = 0;
      ++x->d[word];
    }
  }
  if (word < x->first)
    x->first = word;
}

/* Everything of a number but its digits. */
struct fmt_float {
  int wid;
  int flags;
  int zero_flag;
  char sign;
};

/* What goes before the digits of a number LEN characters long without its
 * sign: returns the blanks still owed after it. */
static int fmt_open(FILE *fp, const struct fmt_float *f, const char *prefix,
                    long long len, int *size) {
  long long fill;

  len += (f->sign != 0) + strlen(prefix);
  fill = f->wid > len ? f->wid - len : 0;
  *size = (int)(len + fill);
  if (!(f->flags & FMT_LEFT) && !f->zero_flag)
    fmt_put(fp, ' ', (int)fill);
  if (f->sign)
    fputc(f->sign, fp);
  while (*prefix)
    fputc(*prefix++, fp);
  if (!(f->flags & FMT_LEFT) && f->zero_flag)
    fmt_put(fp, '0', (int)fill);
  return f->flags & FMT_LEFT ? (int)fill : 0;
}

/* `e+05`, `p-3`: at least MIN digits.  Returns its length; fp may be null. */
static int fmt_exponent(FILE *fp, char letter, int exp, int min) {
  unsigned value = exp < 0 ? -(unsigned)exp : (unsigned)exp;
  int len = 1;

  while (len < FMT_WORD_DIGITS && value >= fmt_pow10[len])
    ++len;
  if (len < min)
    len = min;
  if (fp) {
    fputc(letter, fp);
    fputc(exp < 0 ? '-' : '+', fp);
    for (int i = len - 1; i >= 0; --i)
      fputc('0' + value / fmt_pow10[i] % 10, fp);
  }
  return len + 2;
}

/* %a: 0x1.8p+0 */
static int fmt_hex(FILE *fp, const struct fmt_float *f, unsigned long long m,
                   int e, int precision, int upper) {
  const char *digits = upper ? digs_uc : digs;
  int exp = m ? e + 52 : 0;
  int lead, shown = 13, size, fill;

  if (precision < 0) {
    unsigned long long rest = m & ((1ULL << 52) - 1);
    while (shown > 0 && !(rest & 0xf)) {
      rest >>= 4;
      --shown;
    }
    precision = shown;
  } else if (precision < 13) {
    int drop = 52 - 4 * precision;
    unsigned long long half = 1ULL << (drop - 1);
    unsigned long long rest = m & (2 * half - 1);
    m >>= drop;
    if (rest > half || (rest == half && (m & 1)))
      ++m;
    m <<= drop;
    shown = precision;
  }
  lead = (int)(m >> 52);

  fill = fmt_open(fp, f, upper ? "0X" : "0x",
                  1LL + (precision > 0 || (f->flags & FMT_ALT)) + precision +
                      fmt_exponent(NULL, 'p', exp, 1),
                  &size);
  fputc('0' + lead, fp);
  if (precision > 0 || (f->flags & FMT_ALT))
    fputc('.', fp);
  for (int i = 1; i <= shown; ++i)
    fputc(digits[(m >> (52 - 4 * i)) & 0xf], fp);
  fmt_put(fp, '0', precision - shown);
  fmt_exponent(fp, upper ? 'P' : 'p', exp, 1);
  fmt_put(fp, ' ', fill);
  return size;
}

static int fmt_decimal_number(FILE *fp, const struct fmt_float *f,
                              unsigned long long m, int e, int precision,
                              int conv, int upper) {
  struct fmt_decimal x;
  unsigned unit, lead, at;
  int exp, point, size, fill;
  long long len;

  if (precision < 0)
    precision = 6;
  if (conv == 'g' && precision == 0)
    precision = 1;
  if (precision > INT_MAX - 8) /* 0.0001 has four digits more */
    precision = INT_MAX - 8;

  fmt_decimal_set(&x, m, e);
  unit = fmt_unit_digit(&x);
  lead = fmt_leading_digit(&x);
  if (conv == 'g')
    fmt_round(&x, lead + precision);
  else
    fmt_round(&x, (conv == 'e' ? lead : unit) + 1u + precision);
  lead = fmt_leading_digit(&x); /* 9.99 became 10.0 */
  exp = (int)unit - (int)lead;

  if (conv == 'g') {
    int digits = precision;
    if (exp < -4 || exp >= precision) {
      conv = 'e';
      precision = digits - 1;
      at = lead;
    } else {
      conv = 'f';
      precision = digits - 1 - exp;
      at = unit;
    }
    if (!(f->flags & FMT_ALT)) {
      /* zeros end the fraction where d[] does, at the latest */
      long long most = (long long)x.end * FMT_WORD_DIGITS - 1 - at;
      if (precision > most)
        precision = most > 0 ? (int)most : 0;
      while (precision > 0 && fmt_digit(&x, at + precision) == 0)
        --precision;
    }
  }

  at = conv == 'e' || exp > 0 ? lead : unit;
  point = precision > 0 || (f->flags & FMT_ALT);
  len = 1LL + point + precision;
  if (conv == 'e')
    len += fmt_exponent(NULL, 'e', exp, 2);
  else
    len += unit - at;

  fill = fmt_open(fp, f, "", len, &size);
  if (conv == 'f')
    while (at < unit)
      fputc('0' + fmt_digit(&x, at++), fp);
  fputc('0' + fmt_digit(&x, at++), fp);
  if (point)
    fputc('.', fp);
  while (precision-- > 0)
    fputc('0' + fmt_digit(&x, at++), fp);
  if (conv == 'e')
    fmt_exponent(fp, upper ? 'E' : 'e', exp, 2);
  fmt_put(fp, ' ', fill);
  return size;
}

/* CONV is one of `aAeEfFgG` */
static int ofloat(FILE *fp, double value, int wid, int flags, int precision,
                  int zero_flag, int conv) {
  fmt_double_bits bits = {.d = value};
  struct fmt_float f = {wid, flags, zero_flag, '\0'};
  unsigned long long m = bits.u & ((1ULL << 52) - 1);
  int e = (bits.u >> 52) & 0x7ff;
  int upper = conv < 'a';

  if (bits.u >> 63)
    f.sign = '-';
  else if (flags & FMT_PLUS)
    f.sign = '+';
  else if (flags & FMT_BLANK)
    f.sign = ' ';
  if (precision == INT_MAX)
    precision = -1;
  conv = tolower(conv);

  if (e == 0x7ff) {
    int size, fill;

    if (m && !(flags & (FMT_PLUS | FMT_BLANK)))
      f.sign = '\0';
    f.zero_flag = 0;
    fill = fmt_open(fp, &f, m ? (upper ? "NAN" : "nan") : (upper ? "INF" : "inf"),
                    0, &size);
    fmt_put(fp, ' ', fill);
    return size;
  }

  if (e)
    m |= 1ULL << 52;
  else
    e = 1;
  e -= 1075;
  if (conv == 'a')
    return fmt_hex(fp, &f, m, e, precision, upper);
  return fmt_decimal_number(fp, &f, m, e, precision, conv, upper);
}

static int oint(FILE *fp, unsigned long long n, int base, int wid, int bytes,
                int flags, int max_len) {
  char buf[64];
  char *s = buf;
  int sign = '\0';
  char fill;
  int left = flags & FMT_LEFT;
  int alt_form = flags & FMT_ALT;
  int ucase = flags & FMT_UCASE;
  int prefix_len = 0; /* length of sign or base prefix */
  int d;
  int i;
  int size = 0;

  if (flags & FMT_SIGNED) {
    /* `signed char`, not `char`: plain char is UNSIGNED on ARM, so the cast
       zero-extended and the test was dead -- %hhd printed 128 where it owed
       -128, and reported a width one short with it. gcc.c-torture/execute/
       pr78622 is exactly this ("%hhd" of 4224). The other three widths are
       signed types under every ABI we build for. */
    if ((bytes == 4 && ((int)n < 0)) || (bytes == 8 && ((long long)n < 0)) ||
        (bytes == 2 && ((short)n < 0)) ||
        (bytes == 1 && ((signed char)n < 0))) {
      sign = '-';
      n = -n;
    } else {
      if (flags & FMT_PLUS)
        sign = '+';
      else if (flags & FMT_BLANK)
        sign = ' ';
    }
    prefix_len = !!sign;
  } else if (n > 0 && alt_form) {
    prefix_len = base == 16 ? 2 : 1;
  }
  if (bytes == 1)
    n &= 0x000000ff;
  if (bytes == 2)
    n &= 0x0000ffff;
  if (bytes == 4)
    n &= 0xffffffff;
  d = digits(n, base);
  for (i = 0; i < d; i++) {
    s[d - i - 1] = ucase ? digs_uc[n % base] : digs[n % base];
    n /= base;
  }
  s[d] = '\0';
  fill = (flags & FMT_ZERO) ? '0' : ' ';
  i = d + prefix_len;
  if (max_len < INT_MAX - (sign ? 1 : 0)) {
    max_len += sign ? 1 : 0;
  }

  if (max_len != INT_MAX) {
    wid = max_len;
  }

  if (fill == ' ' && !left)
    while (i++ < wid) {
      fputc(' ', fp);
      ++size;
    }
  if (sign) {
    fputc(sign, fp);
    ++size;
  } else if (prefix_len) {
    fputc('0', fp);
    ++size;
    if (base == 16) {
      fputc(ucase ? 'X' : 'x', fp);
      ++size;
    }
  }
  if (fill == '0' && !left)
    while (i++ < wid) {
      fputc('0', fp);
      ++size;
    }
  size += ostr(fp, buf, 0, 0, max_len, '0');
  if (left)
    while (i++ < wid) {
      fputc(' ', fp);
      ++size;
    }
  return size;
}

static const char *fmt_flags = "-+ #0";

int vfprintf(FILE *fp, const char *fmt, va_list ap) {
  const char *s = fmt;
  int beg = fp->ostat;
  int n = 0;
  while (*s) {
    int c = (unsigned char)*s++;
    int wid = 0;
    int bytes = sizeof(int);
    int flags = 0;
    int left;
    int zero_flag;
    int float_long = 0;
    int max_len = INT_MAX;
    const char *f;
    if (c != '%') {
      fputc(c, fp);
      ++n;
      continue;
    }
    while ((f = strchr(fmt_flags, *s))) {
      flags |= 1 << (f - fmt_flags);
      s++;
    }
    left = flags & FMT_LEFT;
    zero_flag = flags & FMT_ZERO;
    if (*s == '*') {
      wid = va_arg(ap, int);
      if (wid < 0) {
        flags |= FMT_LEFT;
        left = 1;
        wid = -wid;
      }
      s++;
    } else {
      while (isdigit(*s)) {
        wid *= 10;
        wid += *s++ - '0';
      }
    }

    if (*s == '.') {
      ++s;
      flags |= FMT_ZERO;
      if (*s == '*') {
        max_len = va_arg(ap, int);
        s++;
        if (max_len < 0) {
          max_len = INT_MAX;
        }
      } else {
        if (isdigit(*s)) {
          max_len = 0;
        }
        while (isdigit(*s)) {
          max_len *= 10;
          max_len += *s++ - '0';
        }
        if (max_len < 0) {
          max_len = -max_len;
          flags |= FMT_LEFT;
        }
      }
    }

    {
      int l_count = 0;
      while (*s == 'l') {
        l_count++;
        s++;
      }
      if (l_count >= 2)
        bytes = sizeof(long long);
      else if (l_count == 1)
        bytes = sizeof(long);
    }
    while (*s == 'h') {
      bytes = bytes < sizeof(int) ? sizeof(char) : sizeof(short);
      s++;
    }
    if (*s == 'z') {
      bytes = sizeof(size_t);
      s++;
    } else if (*s == 'j') {
      bytes = sizeof(intmax_t);
      s++;
    } else if (*s == 't') {
      bytes = sizeof(ptrdiff_t);
      s++;
    }
    if (*s == 'L') {
      float_long = 1;
      s++;
    }
    switch ((c = *s++)) {
    case 'd':
    case 'i':
      flags |= FMT_SIGNED;
      if (bytes >= (int)sizeof(long long))
        n += oint(fp, va_arg(ap, long long), 10, wid, bytes, flags, max_len);
      else
        n += oint(fp, va_arg(ap, long), 10, wid, bytes, flags, max_len);
      break;
    case 'u':
      flags &= ~FMT_ALT;
      if (bytes >= (int)sizeof(long long))
        n += oint(fp, va_arg(ap, unsigned long long), 10, wid, bytes, flags,
                  max_len);
      else
        n +=
            oint(fp, va_arg(ap, unsigned long), 10, wid, bytes, flags, max_len);
      break;
    case 'o':
      if (bytes >= (int)sizeof(long long))
        n += oint(fp, va_arg(ap, unsigned long long), 8, wid, bytes, flags,
                  max_len);
      else
        n += oint(fp, va_arg(ap, unsigned long), 8, wid, bytes, flags, max_len);
      break;
    case 'p':
      flags |= FMT_ALT;
    case 'x':
      if (bytes >= (int)sizeof(long long))
        n += oint(fp, va_arg(ap, unsigned long long), 16, wid, bytes, flags,
                  max_len);
      else
        n +=
            oint(fp, va_arg(ap, unsigned long), 16, wid, bytes, flags, max_len);
      break;
    case 'X':
      flags |= FMT_UCASE;
      if (bytes >= (int)sizeof(long long))
        n += oint(fp, va_arg(ap, unsigned long long), 16, wid, bytes, flags,
                  max_len);
      else
        n +=
            oint(fp, va_arg(ap, unsigned long), 16, wid, bytes, flags, max_len);
      break;
    case 'c':
      if (left) {
        fputc(va_arg(ap, int), fp);
        ++n;
      }
      while (wid-- > 1) {
        fputc(' ', fp);
        ++n;
      }
      if (!left) {
        fputc(va_arg(ap, int), fp);
        ++n;
      }
      break;
    case 's':
      n += ostr(fp, va_arg(ap, char *), wid, left, max_len, ' ');
      break;
    case 'a':
    case 'A':
    case 'e':
    case 'E':
    case 'f':
    case 'F':
    case 'g':
    case 'G':
      n += ofloat(fp,
                  float_long ? (double)va_arg(ap, long double)
                             : va_arg(ap, double),
                  wid, flags, max_len, zero_flag, c);
      break;
    case 'n':
      *va_arg(ap, int *) = fp->ostat - beg;
      break;
    case '\0':
      s--;
      break;
    default: {
      fputc(c, fp);
      ++n;
    }
    }
  }
  return n;
}

void perror(const char *s) {
  const char *msg = strerror(errno);
  if (s && *s)
    fprintf(stderr, "%s: %s\n", s, msg);
  else
    fprintf(stderr, "%s\n", msg);
}

int vsnprintf(char *dst, size_t sz, const char *fmt, va_list ap) {
  FILE f = {-1, EOF};
  int ret;
  f.obuf = dst;
  // sz == 0 (and dst may be NULL) is the standard "measure length" idiom: count
  // only, write nothing. Guard against the sz - 1 underflow and the terminator
  // store into a NULL/zero-size buffer (which faults once the MPU is active).
  f.osize = (sz > 0) ? (sz - 1) : 0;
  ret = vfprintf(&f, fmt, ap);
  if (dst != NULL && sz > 0)
    dst[f.olen] = '\0';
  return ret;
}

int vsprintf(char *dst, const char *fmt, va_list ap) {
  return vsnprintf(dst, 1 << 20, fmt, ap);
}

int printf(const char *fmt, ...) {
  va_list ap;
  int ret;
  va_start(ap, fmt);
  ret = vfprintf(stdout, fmt, ap);
  va_end(ap);
  return ret;
}

int vprintf(const char *fmt, va_list ap) {
  return vfprintf(stdout, fmt, ap);
}

int fprintf(FILE *fp, const char *fmt, ...) {
  va_list ap;
  int ret;
  va_start(ap, fmt);
  ret = vfprintf(fp, fmt, ap);
  va_end(ap);
  return ret;
}

int sprintf(char *dst, const char *fmt, ...) {
  va_list ap;
  int ret;
  va_start(ap, fmt);
  ret = vsprintf(dst, fmt, ap);
  va_end(ap);
  return ret;
}

int snprintf(char *dst, size_t sz, const char *fmt, ...) {
  va_list ap;
  int ret;
  va_start(ap, fmt);
  ret = vsnprintf(dst, sz, fmt, ap);
  va_end(ap);
  return ret;
}

int fputs(const char *s, FILE *fp) {
  if (!fp)
    return EOF;
  int n = 0;
  while (*s) {
    if (fputc((unsigned char)*s++, fp) == EOF)
      return EOF;
    n++;
  }
  return n;
}

int puts(const char *s) {
  int ret = fputs(s, stdout);
  if (ret == EOF)
    return EOF;
  if (fputc('\n', stdout) == EOF)
    return EOF;
  return ret + 1;
}

/* Chunked, and deliberately without fputc's newline flush: fwrite is the
   bulk/binary path (a compiler writing an object file emits a 0x0A byte
   every ~256 bytes, and flushing on each one made every write a syscall).
   Line-timed console output still goes through fputc/fputs. String sinks
   and unbuffered streams keep the fputc path for its counting semantics. */
size_t fwrite(const void *v, size_t sz, size_t n, FILE *fp) {
  const unsigned char *s = v;
  long total = n * sz;
  long left = total;
  if (total <= 0)
    return 0;
  if (fp->fd < 0 || (fp->osize == 0 && !stdio_lazy_obuf(fp)) || fp->obuf == NULL) {
    while (left > 0) {
      if (fputc(*s++, fp) == EOF)
        return (total - left) / sz;
      left--;
    }
    return n;
  }
  while (left > 0) {
    long room;
    if (fp->olen == 0 && left >= (long)fp->osize) {
      /* buffer is empty and the remainder would fill it anyway: write the
         whole chunk straight through */
      long w = write(fp->fd, (char *)s, left);
      if (w <= 0) {
        fp->istat |= _FILE_ERR;
        break;
      }
      fp->ostat += w;
      s += w;
      left -= w;
      continue;
    }
    room = fp->osize - fp->olen;
    if (room > left)
      room = left;
    memcpy(fp->obuf + fp->olen, s, room);
    fp->olen += room;
    fp->ostat += room;
    s += room;
    left -= room;
    if (fp->olen == fp->osize && fflush(fp))
      break;
  }
  return (total - left) / sz;
}

int fseek(FILE *fp, long offset, int whence) {
  if (stdio_is_memory(fp)) {
    long base;
    if (whence == SEEK_SET)
      base = 0;
    else if (whence == SEEK_CUR)
      base = fp->icur - (fp->back != EOF);
    else if (whence == SEEK_END)
      base = fp->ilen;
    else {
      errno = EINVAL;
      return -1;
    }
    if (offset < -base || offset > fp->isize - base) {
      errno = EINVAL;
      return -1;
    }
    fp->icur = fp->olen = base + offset;
    fp->back = EOF;
    fp->istat &= ~_FILE_EOF;
    return 0;
  }
  if (fp->fd < 0) {
    errno = EBADF;
    return -1;
  }
  fflush(fp);
  if (lseek(fp->fd, offset, whence) < 0)
    return -1;
  fp->ilen = fp->olen = 0;
  fp->icur = 0;
  fp->back = EOF;
  fp->istat &= ~_FILE_EOF;
  return 0;
}

long ftell(FILE *fp) {
  if (stdio_is_memory(fp))
    return fp->icur - (fp->back != EOF);
  if (fp->fd < 0) {
    errno = EBADF;
    return -1;
  }
  fflush(fp);
  return lseek(fp->fd, 0, SEEK_CUR) - fp->ilen + fp->icur;
}

void rewind(FILE *fp) {
  (void)fseek(fp, 0, SEEK_SET);
  clearerr(fp);
}

int fgetpos(FILE *fp, fpos_t *pos) {
  long off = ftell(fp);
  if (off < 0)
    return -1;
  *pos = off;
  return 0;
}

int fsetpos(FILE *fp, const fpos_t *pos) {
  return fseek(fp, *pos, SEEK_SET);
}

int ferror(FILE *fp) {
  return (fp->istat & _FILE_ERR) != 0;
}

int pclose(FILE *stream) {
  int ret = fclose(stream);
  if (ret < 0)
    return EOF;
  return ret;
}

int renameat2(int olddirfd, const char *oldpath, int newdirfd,
              const char *newpath, unsigned int flags) {
  const rename_context context = {
      .olddirfd = olddirfd,
      .oldpath = oldpath,
      .newdirfd = newdirfd,
      .newpath = newpath,
      .flags = flags,
  };
  return trigger_syscall(sys_renameat2, &context);
}

int renameat(int olddirfd, const char *oldpath, int newdirfd,
             const char *newpath) {
  return renameat2(olddirfd, oldpath, newdirfd, newpath, 0);
}

int rename(const char *oldpath, const char *newpath) {
  return renameat2(AT_FDCWD, oldpath, AT_FDCWD, newpath, 0);
}

FILE *fmemopen(void *buf, size_t size, const char *mode) {
  FILE *fp;
  size_t length = 0;
  int flags = stdio_parse_mode(mode);

  if (flags < 0)
    return NULL;
  /* nothing to allocate, nothing given */
  if (buf == NULL && size == 0) {
    errno = EINVAL;
    return NULL;
  }

  fp = stdio_new_stream();
  if (fp == NULL)
    return NULL;
  fp->fd = -1;
  if (buf == NULL) {
    buf = malloc(size);
    if (buf == NULL) {
      free(fp);
      errno = ENOMEM;
      return NULL;
    }
    memset(buf, 0, size);
    fp->iown = 1;
  } else if (flags & O_TRUNC) {
    if (size > 0)
      *(char *)buf = '\0';
  } else if (flags & O_APPEND) {
    length = strnlen(buf, size);
  } else {
    /* "r" and "r+": the buffer's SIZE bytes are the data, NULs too */
    length = size;
  }

  fp->ibuf = buf;
  fp->obuf = buf;
  fp->isize = size;
  if (flags & O_WRONLY || flags & O_RDWR)
    fp->osize = fp->isize;
  fp->ilen = length;
  ((struct stdio_node *)fp)->append = (flags & O_APPEND) != 0;
  fp->icur = fp->olen = (flags & O_APPEND) ? length : 0;
  fp->back = EOF;
  stdio_link_stream(fp);
  return fp;
}

/*
 * Read up to and including `delimiter`, growing the caller's buffer to fit.
 *
 * This was a stub that printed "TODO: Implement getdelim" and returned -1,
 * which is how `grep` first behaved on this device: it opened its input, asked
 * for a line, was told there wasn't one, and printed the TODO instead of the
 * match. A stub that announces itself is kinder than one that returns garbage,
 * but it is still a function that exists in the header and not in the library.
 *
 * `*n` is the size of the BUFFER, not the length of the line -- that is the
 * part of the contract worth stating, because the `getline` that used to live
 * in stdio/scanf.yc got it wrong in both directions: it reported the character count
 * back in `*n`, and it assumed any buffer it was handed was at least 128 bytes
 * and wrote into it on that assumption. A caller passing a 16-byte buffer with
 * `*n = 16` -- which is exactly what the interface invites -- had its heap
 * overwritten. Everything routes through here now, so there is one place that
 * knows how big the buffer is.
 */
ssize_t getdelim(char **lineptr, size_t *n, int delimiter, FILE *stream) {
  size_t used = 0;
  int c;

  if (lineptr == NULL || n == NULL || stream == NULL) {
    errno = EINVAL;
    return -1;
  }

  if (*lineptr == NULL || *n < 2) {
    char *fresh = realloc(*lineptr, 128);
    if (fresh == NULL) {
      errno = ENOMEM;
      stream->istat |= _FILE_ERR;
      return -1;
    }
    *lineptr = fresh;
    *n = 128;
  }

  while ((c = fgetc(stream)) != EOF) {
    /* Room for this character and the terminator, always. */
    if (used + 2 > *n) {
      size_t want = *n * 2;
      char *fresh = realloc(*lineptr, want);
      if (fresh == NULL) {
        errno = ENOMEM;
        stream->istat |= _FILE_ERR;
        return -1;
      }
      *lineptr = fresh;
      *n = want;
    }
    (*lineptr)[used++] = (char)c;
    if (c == delimiter) {
      break;
    }
  }

  /* End of input with nothing read is the only -1 that is not an error, and
   * the caller tells the two apart with ferror() rather than by the return. */
  if (used == 0) {
    return -1;
  }
  (*lineptr)[used] = '\0';
  return (ssize_t)used;
}

void clearerr(FILE *fp) {
  fp->istat &= ~(_FILE_EOF | _FILE_ERR);
}

int setvbuf(FILE *fp, char *buf, int mode, size_t size) {
  char *fresh = NULL;
  int owned = 0;

  if (mode != _IOFBF && mode != _IOLBF && mode != _IONBF) {
    errno = EINVAL;
    return -1;
  }
  if (fp->fd < 0) {
    errno = EBADF;
    return -1;
  }
  if (fflush(fp))
    return -1;

  /* a caller's buffer of no bytes is no buffer */
  if (mode == _IONBF || (buf != NULL && size == 0)) {
    size = 0;
  } else if (buf != NULL) {
    fresh = buf;
  } else {
    if (size == 0)
      size = BUFSIZ;
    fresh = malloc(size);
    if (fresh == NULL) {
      errno = ENOMEM;
      return -1;
    }
    owned = 1;
  }

  /* oown may be STDIO_OBUF_LAZY: nothing allocated yet */
  if (fp->oown == 1 && fp->obuf != fresh)
    free(fp->obuf);
  fp->obuf = fresh;
  fp->oown = owned;
  fp->osize = size;
  fp->olen = 0;
  fp->full = mode == _IOFBF;
  return 0;
}

void setbuf(FILE *fp, char *buf) {
  setvbuf(fp, buf, buf ? _IOFBF : _IONBF, BUFSIZ);
}

int vdprintf(int fildes, const char *format, va_list ap) {
  char buf[BUFSIZ];
  FILE f = {fildes, EOF, NULL, buf, 0, sizeof(buf)};
  int ret = vfprintf(&f, format, ap);
  /* a full buffer was flushed on the way: its failure is in istat */
  if (f.olen > 0 && write(fildes, f.obuf, f.olen) != f.olen)
    return -1;
  return (f.istat & _FILE_ERR) ? -1 : ret;
}

int dprintf(int fildes, const char *format, ...) {
  va_list ap;
  int ret;
  va_start(ap, format);
  ret = vdprintf(fildes, format, ap);
  va_end(ap);
  return ret;
}

int fileno(FILE *fp) {
  if (fp == NULL) {
    errno = EBADF;
    return -1;
  }
  return fp->fd;
}
