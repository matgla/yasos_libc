#!/bin/sh
# The header annotations (sys/_attrs.h, the modules' C headers) checked with tcc: every line
# marked HIT warns and no other line does, in yasc and in regular C.
#
#   tests/annotations/check.sh [path/to/armv8m-yasc]   (default: apps/yascc's)
#
# With and without -fno-builtin: tcc's string builtins (strchr, strrchr,
# strstr, strpbrk) must say what the declarations say.
here=$(cd "$(dirname "$0")" && pwd)
libc=$(cd "$here/../.." && pwd)
tcc=${1:-$libc/../../apps/yascc/armv8m-yasc}
# tcc's headers beside it; bin/armv8m-yasc (build_rootfs.sh's cross) uses the tree's
tinc=$(dirname "$tcc")/include
[ -d "$tinc" ] || tinc=$libc/../../apps/yascc/include
inc="-nostdinc -I$libc/include -I$tinc"
# libc's headers that are modules' (stdio.h, unistd.h, ...) import them under
# tcc: their interfaces, built here from this tree's sources
mods=$(mktemp -d)
trap 'rm -rf "$mods"' EXIT
if ! make -s -C "$libc" BUILD="$mods" YASC_TCC="$tcc" module-headers >"$mods/log" 2>&1; then
  echo "FAIL the module interfaces did not build:"
  cat "$mods/log"
  exit 1
fi
inc="$inc -fmodule-dir=$mods/modules"
fail=0

# of the diagnostics on stdin, those on a line of FILE marked `HIT: TEXT` that
# do not say TEXT
wrong_text() { # FILE
  while IFS= read -r diag; do
    n=$(printf '%s\n' "$diag" | sed -n "s|^.*$1:\([0-9]*\): .*|\1|p")
    [ -n "$n" ] || continue
    text=$(sed -n "${n}s|.*/\* HIT: \(.*[^ ]\) *\*/.*|\1|p" "$here/$1")
    case $diag in *"$text"*) ;; *) printf '%s\n' "$diag" ;; esac
  done
}

check() { # FILE FLAGS...
  file=$1
  shift
  # every diagnostic, not the first 8 (the safe default's -fmax-errors); the
  # cases are functions without prototypes on purpose, and a stub (sockets,
  # inotify) is declared like the rest
  out=$("$tcc" $inc -fsyntax-only -Wall -fmax-errors=0 -Wno-missing-prototypes -Wno-unimplemented-call "$@" "$here/$file" 2>&1)
  warned=$(printf '%s\n' "$out" | sed -n "s|^.*$file:\([0-9]*\): .*|\1|p" | sort -un)
  marked=$(grep -n 'HIT' "$here/$file" | grep -v 'marked HIT' | cut -d: -f1 | sort -un)
  if [ "$warned" != "$marked" ]; then
    echo "FAIL $file $*: warned on lines" $warned "; expected" $marked
    printf '%s\n' "$out"
    fail=1
  elif [ -n "$(printf '%s\n' "$out" | wrong_text "$file")" ]; then
    echo "FAIL $file $*: a line warns of something else than its HIT says"
    printf '%s\n' "$out" | wrong_text "$file"
    fail=1
  else
    echo "ok   $file $* ($(printf '%s\n' "$marked" | grep -c .) lines warn)"
  fi
}

check yasc_hits.c -std=yasc
check yasc_hits.c -std=yasc -fno-builtin
check yasc_refused.c -std=yasc
check yasc_refused.c -std=yasc -fno-builtin
check yasc_clean.c -std=yasc
check yasc_clean.c -std=yasc -fno-builtin
check c_use.c -ccompat
exit $fail
