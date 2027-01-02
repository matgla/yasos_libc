/* yasc (-std=yasc -Wall): what the declarations refuse, one thing a line.  Each
 * line marked HIT with a text warns, every diagnostic there says the text, and no other
 * line does. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wchar.h>

/* restrict: what these write overlaps nothing else they are given.  A plain
   view may be shared, so it is refused; an exclusive pointer is not. */
void r_memcpy(out char *d, char *s) { @discard(memcpy(d, s, 4)); }       /* HIT: a view may be shared */
void r_mempcpy(out char *d, char *s) { @discard(mempcpy(d, s, 4)); }     /* HIT: a view may be shared */
void r_memccpy(inout char *d, char *s) { @discard(memccpy(d, s, 0, 4)); } /* HIT: a view may be shared */
void r_strncpy(out char *d, char *s) { @discard(strncpy(d, s, 4)); }     /* HIT: a view may be shared */
void r_stpncpy(out char *d, char *s) { @discard(stpncpy(d, s, 4)); }     /* HIT: a view may be shared */
void r_strlcpy(?out char *d, char *s) { @discard(strlcpy(d, s, 4)); }   /* HIT: a view may be shared */
void r_strlcat(inout char *d, char *s) { @discard(strlcat(d, s, 4)); }   /* HIT: a view may be shared */
void r_snprintf(out char *d) { @discard(snprintf(d, 4, "x")); }          /* HIT: a view may be shared */
void r_vsnprintf(out char *d, va_list ap) { @discard(vsnprintf(d, 4, "x", ap)); } /* HIT: a view may be shared */
void r_wmemcpy(out wchar_t *d, wchar_t *s) { @discard(wmemcpy(d, s, 4)); } /* HIT: a view may be shared */
void r_asctime_r(struct tm *t, out char *b) { @discard(asctime_r(t, b)); } /* HIT: a view may be shared */
void r_fread(inout char *d, inout FILE *f) { @discard(fread(d, 1, 4, f)); } /* HIT: a view may be shared */

void e_memcpy(out char *restrict d, char *s) { @discard(memcpy(d, s, 4)); }
void e_mempcpy(out char *restrict d, char *s) { @discard(mempcpy(d, s, 4)); }
void e_memccpy(inout char *restrict d, char *s) { @discard(memccpy(d, s, 0, 4)); }
void e_strncpy(out char *restrict d, char *s) { @discard(strncpy(d, s, 4)); }
void e_stpncpy(out char *restrict d, char *s) { @discard(stpncpy(d, s, 4)); }
void e_strlcpy(?out char *restrict d, char *s) { @discard(strlcpy(d, s, 4)); }
void e_strlcat(inout char *restrict d, char *s) { @discard(strlcat(d, s, 4)); }
void e_snprintf(out char *restrict d) { @discard(snprintf(d, 4, "x")); }
void e_vsnprintf(out char *restrict d, va_list ap) { @discard(vsnprintf(d, 4, "x", ap)); }
void e_wmemcpy(out wchar_t *restrict d, wchar_t *s) { @discard(wmemcpy(d, s, 4)); }
void e_asctime_r(struct tm *t, out char *restrict b) { @discard(asctime_r(t, b)); }
void e_fread(inout char *restrict d, inout FILE *f) { @discard(fread(d, 1, 4, f)); }
void e_memmove(out char *d, char *s) { @discard(memmove(d, s, 4)); } /* it may overlap */

/* the ones nothing bounds: `restrict` shows once the unsafe is said */
#pragma tcc diagnostic push
#pragma tcc diagnostic ignored "-Wyasc-unsafe-call"
void r_stpcpy(out char *d, char *s) { @discard(stpcpy(d, s)); }          /* HIT: a view may be shared */
void r_strcat(inout char *d, char *s) { @discard(strcat(d, s)); }        /* HIT: a view may be shared */
void r_strncat(inout char *d, char *s) { @discard(strncat(d, s, 4)); }   /* HIT: a view may be shared */
void r_vsprintf(out char *d, va_list ap) { @discard(vsprintf(d, "x", ap)); } /* HIT: a view may be shared */
#pragma tcc diagnostic ignored "-Wdeprecated-declarations"
void r_strcpy(out char *d, char *s) { @discard(strcpy(d, s)); }          /* HIT: a view may be shared */
void r_sprintf(out char *d) { @discard(sprintf(d, "x")); }               /* HIT: a view may be shared */
#pragma tcc diagnostic pop

/* deprecated, in unsafe too */
int d_atoi(char *s) { return atoi(s); }                                  /* HIT: 'stdlib.conv.atoi' is deprecated */
int d_strtok(inout char *s) { return strtok(s, " ") != nullptr; }        /* HIT: 'string.str.strtok' is deprecated */
int d_tmpnam(void) { return tmpnam(nullptr) != nullptr; }                /* HIT: 'stdio.fs.tmpnam' is deprecated */
void d_strcpy(out char *restrict d, char *s) {
  unsafe {
    @discard(strcpy(d, s));                                              /* HIT: 'string.str.strcpy' is deprecated */
  }
}
void d_sprintf(out char *restrict d) {
  unsafe {
    @discard(sprintf(d, "x"));                                           /* HIT: 'stdio.print.sprintf' is deprecated */
  }
}
