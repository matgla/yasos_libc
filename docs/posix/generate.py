#!/usr/bin/env python3
"""generate.py CACHE_DIR [OUT_DIR] -- write the POSIX.1-2024 name list of every
header: OUT_DIR/X.posix (sys/types.posix, ...), the --posix input of the module
audit scripts. OUT_DIR defaults to this script's directory.

The standard does not change, so this runs once; the lists are kept in the tree
and may be corrected by hand (a rerun overwrites them: fix the parser too).

Pages missing from CACHE_DIR (an empty directory of its own) are downloaded.
Run as `python3 -I generate.py ...`.

A list holds one name per line ("struct x" for a tag), "?" in front of a name
the header need not define, "# [XSI]" after one that belongs to an option.
"# [C23]" marks a name C23 puts in the header that POSIX.1-2024 (based on C17)
does not list yet: they come from the C23 table below, not from the page.
"# check: NAME" lines are words from the page's prose that the parser could not
classify: look at the page before trusting the list about them.
"""
import os
import re
import sys
import time
import urllib.request
from html.parser import HTMLParser

BASE = "https://pubs.opengroup.org/onlinepubs/9799919799/"
IDENT = r"[A-Za-z_]\w*"
KEYWORDS = set("""char const double enum extern float int long restrict short
signed struct union unsigned void volatile _Bool _Noreturn _Complex""".split())


# Names a page defines only in running text or in an unmarked list, read from
# the page by hand.
PROSE = {
    "arpa/inet.h": "INET_ADDRSTRLEN INET6_ADDRSTRLEN",
    "dirent.h": "struct_dirent",
    "errno.h": "errno",
    "netinet/in.h": "in6addr_any in6addr_loopback IN6ADDR_ANY_INIT IN6ADDR_LOOPBACK_INIT htonl htons ntohl ntohs",
    # in XSH (asprintf.html), left off the header's page
    "stdio.h": "asprintf vasprintf",
    "fcntl.h": "SEEK_SET SEEK_CUR SEEK_END",
    "fenv.h": "FE_ALL_EXCEPT",
    # the mask paragraph says "shall contain", not "shall define": missed
    "locale.h": "LC_ALL_MASK LC_GLOBAL_LOCALE LC_COLLATE_MASK LC_CTYPE_MASK LC_MESSAGES_MASK LC_MONETARY_MASK LC_NUMERIC_MASK LC_TIME_MASK",
    "math.h": "MATH_ERREXCEPT",
    "mqueue.h": "O_RDONLY O_WRONLY O_RDWR O_CREAT O_EXCL O_NONBLOCK",
    "netdb.h": "IPPORT_RESERVED",
    # the two type definitions spell out their enumeration constants
    "search.h": "ENTRY struct_entry FIND ENTER preorder postorder endorder leaf",
    "semaphore.h": "O_CREAT O_EXCL SEM_FAILED",
    "setjmp.h": "jmp_buf sigjmp_buf",
    "stdarg.h": "va_start va_arg va_copy va_end",
    "stdatomic.h": "atomic_flag ATOMIC_FLAG_INIT ATOMIC_VAR_INIT kill_dependency",
    "stdint.h": " ".join(
        f"{u}int{kind}{w}_t" for u in ("", "u")
        for kind in ("", "_least", "_fast") for w in (8, 16, 32, 64))
        + " intptr_t uintptr_t intmax_t uintmax_t INTMAX_C UINTMAX_C "
        + " ".join(f"{u}INT{w}_C" for u in ("", "U") for w in (8, 16, 32, 64)),
    "stdnoreturn.h": "noreturn",
    "sys/mman.h": "MAP_FAILED",
    "sys/shm.h": "SHM_FAILED",
    "sys/socket.h": "CMSG_NXTHDR",
    "sys/stat.h": "UTIME_NOW UTIME_OMIT st_atime st_ctime st_mtime",
    "sys/time.h": "FD_CLR FD_ISSET FD_SET FD_ZERO FD_SETSIZE",
    "sys/utsname.h": "struct_utsname",
    "sys/wait.h": "P_ALL P_PGID P_PID",
    "time.h": "getdate_err",
    "unistd.h": "O_CLOEXEC O_CLOFORK SEEK_SET SEEK_CUR SEEK_END ?environ",
}


class Page(HTMLParser):
    """The normative DESCRIPTION as a list of (kind, text, options) blocks."""

    def __init__(self):
        super().__init__(convert_charrefs=True)
        self.active = False
        self.done = False
        self.heading = None
        self.opts = []           # open option marks, innermost last
        self.code = None         # option label seen, waiting for opt-start
        self.sup = False
        self.stack = []          # [kind, parts, options at start]
        self.blocks = []

    def handle_starttag(self, tag, attrs):
        a = dict(attrs)
        if tag == "h4":
            self.heading = []
        if tag == "div" and a.get("class") == "box" and self.active:
            self.box = True
        m = re.match(r"javascript:open_code\('([^']*)'\)", a.get("href") or "")
        if m:
            self.code = m.group(1).replace("%20", " ")
        if tag == "sup":
            self.sup = True
        if tag == "img":
            alt = a.get("alt") or ""
            if "Option Start" in alt:
                self.opts.append(self.code or "?")
            elif "Option End" in alt and self.opts:
                self.opts.pop()
        if not self.active:
            return
        if tag == "p" and self.stack and self.stack[-1][0] == "td":
            return
        if tag in ("dt", "pre", "p", "dd", "td", "li"):
            if tag != "pre":
                self.close(("dt", "p", "dd", "td", "li"))
            self.stack.append([tag, [], list(self.opts)])
        elif tag in ("b", "i") and self.stack:
            self.stack[-1][1].append("\x01" if tag == "b" else "")

    def handle_endtag(self, tag):
        if tag == "sup":
            self.sup = False
        if tag == "h4" and self.heading is not None:
            title = "".join(self.heading).strip()
            self.heading = None
            if title == "DESCRIPTION" and not self.done:
                self.active = True
            elif self.active:
                self.finish()
        if not self.active:
            return
        if tag in ("dt", "pre", "p", "dd", "td", "li"):
            self.close((tag,))
        elif tag == "b" and self.stack:
            self.stack[-1][1].append("\x02")

    def handle_data(self, data):
        if self.heading is not None:
            self.heading.append(data)
            return
        if not self.active:
            return
        if "informative" in data and "following sections" in data:
            self.finish()
            return
        if self.sup:
            return
        if self.stack:
            block = self.stack[-1]
            if not "".join(block[1]).strip() and data.strip():
                block[2] = list(self.opts)
            if block[0] == "pre":
                # remember the options of each line of a prototype list
                mark = ",".join(self.opts)
                data = data.replace("\n", "\n\x03" + mark + "\x04")
            block[1].append(data)
        elif data.strip():
            self.blocks.append(("bare", data, list(self.opts)))

    def close(self, kinds):
        if self.stack and self.stack[-1][0] in kinds:
            kind, parts, opts = self.stack.pop()
            self.blocks.append((kind, "".join(parts), opts))

    def finish(self):
        while self.stack:
            self.close((self.stack[-1][0],))
        self.active, self.done = False, True


def _c23_conv(prefix, conv):
    """PRIdN ... PRIdMAX PRIdPTR: one conversion's macro family (C 7.8.1)."""
    out = []
    for kind in ("", "LEAST", "FAST"):
        out += [f"{prefix}{conv}{kind}{n}" for n in (8, 16, 32, 64)]
    return out + [f"{prefix}{conv}MAX", f"{prefix}{conv}PTR"]


# What C23 adds to a header POSIX.1-2024 shares with C: header -> (names,
# names of those the header need not define).
C23 = {
    # 7.8.1: the binary conversions; PRIB* only where fprintf takes %B
    "inttypes.h": (_c23_conv("PRI", "b") + _c23_conv("PRI", "B") + _c23_conv("SCN", "b"),
                   set(_c23_conv("PRI", "B"))),
    # 7.22: the version and the widths
    "stdint.h": (["__STDC_VERSION_STDINT_H__"]
                 + [f"{u}INT{k}{w}_WIDTH" for u in ("", "U")
                    for k in ("", "_LEAST", "_FAST") for w in (8, 16, 32, 64)]
                 + [f"{n}_WIDTH" for n in ("INTPTR", "UINTPTR", "INTMAX", "UINTMAX", "PTRDIFF",
                                           "SIG_ATOMIC", "SIZE", "WCHAR", "WINT")], set()),
    # 7.23.1: the version and the longest NaN printf writes
    "stdio.h": (["__STDC_VERSION_STDIO_H__", "_PRINTF_NAN_LEN_MAX"], set()),
    # 7.26.6.2
    "string.h": (["memset_explicit"], set()),
    # 7.30: the version and the UTF-8 character
    "uchar.h": (["__STDC_VERSION_UCHAR_H__", "char8_t", "c8rtomb", "mbrtoc8"], set()),
}


# Names a page only mentions: header -> names parse() must not list.
NOT_DEFINED = {
    # the two types regoff_t is as wide as
    "regex.h": "ptrdiff_t ssize_t",
    # only their limits are <stdint.h>'s
    "stdint.h": "sig_atomic_t wchar_t wint_t",
}

# Enumeration constants a page names that parse() does not find.
ENUM_CONSTANTS = {
    "threads.h": "mtx_plain mtx_recursive mtx_timed thrd_busy thrd_error "
                 "thrd_nomem thrd_success thrd_timedout",
}


def prototype_name(decl):
    decl = re.sub(r"\[[^\]]*\]", "", decl)
    m = re.search(r"\(\s*\*\s*(" + IDENT + r")\s*\(", decl)
    if m:                        # a function returning a function pointer
        return m.group(1)
    for m in re.finditer("(" + IDENT + r")\s*\(", decl):
        if m.group(1) not in KEYWORDS:
            return m.group(1)
    ids = [x for x in re.findall(IDENT, decl) if x not in KEYWORDS]
    return ids[-1] if ids else None


def parse(html, header):
    page = Page()
    page.feed(html)
    page.finish()
    want = {}                    # name -> option codes
    optional = set()
    check = set()
    indeterminate = set()        # limits.h values that may be left undefined
    if header == "limits.h":
        a = html.index("</a>Runtime Invariant Values (Possibly Indeterminate)")
        b = html.index("</a>Runtime Increasable Values", a)
        indeterminate = set(re.findall(r"<dt>\{(\w+)\}", html[a:b]))

    def add(name, opts, opt=False):
        codes = sorted({c for o in opts for c in o.split()})
        if name not in want or len(codes) < len(want[name]):
            want[name] = codes
        if opt:
            optional.add(name)

    for kind, text, opts in page.blocks:
        plain = text.replace("\x01", "").replace("\x02", "")
        words = re.sub(r"\x03[^\x04]*\x04", " ", plain).split()
        if kind != "bare" and words and all(
                re.fullmatch(r"_?[A-Z][A-Z0-9]*_\w*[A-Z0-9]|[A-Z]{4,}|memory_order_\w+", w)
                for w in words):
            for w in words:
                add(w, opts)
            continue
        if kind == "dt":
            # errno.h writes its names as [E2BIG]
            s = re.sub(r"^\[(E[A-Z0-9]+)\]$", r"\1", plain.strip())
            tag = re.fullmatch(r"(struct|union)\s+" + IDENT, s)
            if tag:
                add(s, opts)
                continue
            for part in s.split(","):
                m = re.fullmatch(r"\s*(\{?)(" + IDENT + r")\}?\s*(\([^)]*\))?\s*",
                                 part)
                if m and len(m.group(2)) > 1:
                    add(m.group(2), opts, m.group(2) in indeterminate)
        elif kind == "pre":
            lines, codes = [], []
            for line in plain.split("\n"):
                m = re.match(r"\x03([^\x04]*)\x04", line)
                mark = m.group(1).split(",") if m and m.group(1) else []
                line = re.sub(r"\x03[^\x04]*\x04", "", line)
                lines.append(line)
                codes.append(mark or opts)
            if ";" not in plain and "(" not in plain:
                continue         # structure members
            cur, cur_opts = "", None
            for line, mark in zip(lines, codes):
                if not line.strip():
                    continue
                if cur_opts is None:
                    cur_opts = mark
                cur += " " + line.strip()
                # one declaration ends at ';' or at a balanced ')' (the page
                # forgets some semicolons)
                if cur.endswith(";") or (cur.endswith(")")
                                         and cur.count("(") == cur.count(")")):
                    d = cur.rstrip(";").strip()
                    if "(" in d or d.startswith("extern "):
                        decls = d.split(",") if d.startswith("extern ") \
                            and "(" not in d else [d]
                        for one in decls:
                            n = prototype_name(one)
                            if n:
                                add(n, cur_opts)
                    cur, cur_opts = "", None
        elif kind == "td":
            s = plain.replace("\xa0", " ").strip()
            if re.fullmatch(r"[A-Z][A-Z0-9_]{2,}|M_\w+l|atomic_\w+_?t?", s):
                add(s, opts)
            elif header == "tgmath.h":
                for n in re.findall("(" + IDENT + r")\s*\(\)", s):
                    add(n, opts)
        elif kind in ("p", "dd", "li", "bare"):
            flat = " ".join(text.split())
            if not re.search(r"shall(\s+also)?\s+(define|declare|be\s+defined"
                             r"|be\s+declared)", flat):
                continue
            for m in re.finditer("\x01\\s*((?:struct|union)\\s+)?(" + IDENT
                                 + ")\\s*\x02", flat):
                n, after = m.group(2), flat[m.end():]
                before = flat[:m.start()]
                if m.group(1):
                    # "the struct timespec structure" (aio.h, mqueue.h)
                    add(f"{m.group(1).strip()} {n}", opts)
                    continue
                if re.search(r"\bThe tag\s*$", before):
                    # "The tag tm shall be declared as naming an incomplete
                    # structure type" (wchar.h, spawn.h, mqueue.h)
                    add(f"struct {n}", opts)
                    continue
                if len(n) == 1 or n == "_t" or n in KEYWORDS or n in ("typedef", "if", "include"):
                    continue
                if re.match(r"\s+column\b", after):
                    # "the names in the Identifier column": a table's column
                    # heading, not something the header defines
                    check.add(n)
                    continue
                if re.search(r"\b(structure|union)\s*$", before):
                    word = before.split()[-1].replace("structure", "struct")
                    add(f"{word} {n}", opts)
                elif re.match(r"\s*(structure type|union type)", after):
                    add(n, opts)
                elif re.match(r"\s*(structure|union)\b", after):
                    word = "union" if re.match(r"\s*union", after) else "struct"
                    add(n if n.endswith("_t") else f"{word} {n}", opts)
                elif n.endswith("_t") or re.search(r"\btypes?\b", after[:80]) \
                        or re.search(r"\btype\s*$", before):
                    add(n, opts)
                else:
                    check.add(n)
            for n in re.findall(r"\b([A-Z][A-Z0-9]*_[A-Z0-9_]+|NULL)\b", flat):
                check.add(n)
            if re.search(r"shall define NULL\b", flat):
                add("NULL", opts)

    for n in PROSE.get(header, "").split():
        add(n.lstrip("?").replace("struct_", "struct "), [], n.startswith("?"))
    for n in ENUM_CONSTANTS.get(header, "").split():
        add(n, [])
    for n in NOT_DEFINED.get(header, "").split():
        want.pop(n, None)
    if header == "inttypes.h":
        # the page's PRIdN ... SCNxPTR tables, for the required widths
        for n in [n for n in want if n.startswith(("PRI", "SCN"))]:
            want.pop(n)
        for family, conversions in (("PRI", "diouxX"), ("SCN", "dioux")):
            for c in conversions:
                for kind in ("", "LEAST", "FAST"):
                    for w in (8, 16, 32, 64):
                        add(f"{family}{c}{kind}{w}", [])
                add(f"{family}{c}MAX", [])
                add(f"{family}{c}PTR", [])
    if header == "stdint.h":
        # INTN_MAX, uintN_t, ... stand for the required widths
        for n in [n for n in want if re.search(r"INT(_LEAST|_FAST)?N_", n)]:
            codes = want.pop(n)
            for w in (8, 16, 32, 64):
                add(n.replace("N_", f"{w}_", 1), codes)

    want.pop("sigval", None)     # signal.h: "the sigval union", as union sigval

    known = set(want) | {n.split()[-1] for n in want}
    return want, optional, sorted(check - known)


def fetch(cache, rel):
    path = os.path.join(cache, rel.replace("/", "__"))
    if not os.path.exists(path):
        req = urllib.request.Request(BASE + rel,
                                     headers={"User-Agent": "posix-name-list"})
        with urllib.request.urlopen(req, timeout=30) as r:
            data = r.read()
        with open(path, "wb") as f:
            f.write(data)
        time.sleep(0.3)
    return open(path, encoding="utf-8", errors="replace").read()


def main():
    if len(sys.argv) not in (2, 3):
        sys.exit(__doc__)
    cache = sys.argv[1]
    out = sys.argv[2] if len(sys.argv) == 3 else \
        os.path.dirname(os.path.abspath(__file__))
    os.makedirs(cache, exist_ok=True)
    index = fetch(cache, "idx/head.html")
    pages = sorted(set(re.findall(r'href="\.\./basedefs/([\w.]+\.h\.html)', index)))
    if not pages:
        sys.exit("no headers found in the index page")
    listed = set()
    for page in pages:
        # basedefs/sys_types.h.html is <sys/types.h>
        header = page[:-len(".html")]
        header = re.sub(r"^(sys|arpa|net|netinet)_", r"\1/", header)
        want, optional, check = parse(fetch(cache, "basedefs/" + page), header)
        c23, c23_optional = C23.get(header, ((), set()))
        for n in c23:
            if n not in want:
                want[n] = ["C23"]
                if n in c23_optional:
                    optional.add(n)
        dest = os.path.join(out, header[:-2] + ".posix")
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        with open(dest, "w", encoding="utf-8") as f:
            f.write(f"# <{header}>, POSIX.1-2024. Written by generate.py from\n"
                    f"# {BASE}basedefs/{page}\n")
            for n, codes in want.items():
                line = ("?" if n in optional else "") + n
                if codes:
                    line = f"{line:<31} # [{' '.join(codes)}]"
                f.write(line + "\n")
            for n in check:
                f.write(f"# check: {n}\n")
        listed |= set(want)
        print(f"{header:<22} {len(want):4} names  {len(check):3} to check")
    # every interface of the system interfaces volume belongs to some header
    functions = set(re.findall(r'href="\.\./functions/[\w.]+\.html"[^>]*><i>(\w+)</i>',
                               fetch(cache, "idx/functions.html")))
    # asctime_r, ctime_r: removed by Issue 8; environ: no header declares it
    lost = sorted(functions - listed - {"asctime_r", "ctime_r", "environ"})
    print(f"{len(functions)} interfaces in the index, {len(lost)} on no list:",
          " ".join(lost) or "-")


if __name__ == "__main__":
    main()
