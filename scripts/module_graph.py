#!/usr/bin/env python3
# Print the yasc module dependency graph of this libc tree.
# Usage: module_graph.py TCC [--flags "…"] [--dot | --mermaid]
#   TCC: the cross compiler (used for -fmodule-deps, no compilation)
#   --flags: the include flags, the same ones the Makefile passes (CFLAGS).
#     Without them -fmodule-deps stops at an #include it cannot find, and the
#     imports behind it are missing from the graph.
#   Output (default): one line per module, "NAME -> deps", then any cycles.
#   --dot / --mermaid: the same graph as a diagram source.
#
# Three kinds of edge, marked in the output:
#   import         an `import M;` this source writes: the module's definitions
#                  are needed, so M must be compiled first (module_order.sh
#                  orders on these alone).
#   header-import  tcc reached M through M's C header (#pragma yasc import in
#                  a generated header): a dependency, not this file's will.
#   header-name    this source #includes <h.h> and a module named h exists: its
#                  generated header carries `#pragma yasc import h`, so the
#                  include is an edge even when the header is not in the tree
#                  yet (tcc only says "not found" then). Computed from the
#                  source, not from tcc, so the cycle a missing header hides is
#                  still shown.
#   disabled       an `import` or `#include` the source has commented out: a
#                  work around a cycle that is reported, not followed.
# A module's own header re-#includes itself, so self-edges are dropped.

import re
import subprocess
import sys


def module_name(text):
    m = re.search(r"^module (?:public |private )?([A-Za-z0-9_.]+);", text, re.M)
    return m.group(1) if m else None


def discover(sources):
    """(path, module name) for every .yc that declares a module."""
    found = []
    for src in sources:
        try:
            text = open(src, encoding="utf-8", errors="replace").read()
        except OSError:
            continue
        name = module_name(text)
        if name:
            found.append((src, name))
    return found


def deps(tcc, flags, src):
    """(imports, header-imports, unresolved includes, includes, disabled edges)."""
    out = subprocess.run([tcc] + flags + ["-fmodule-deps", src], capture_output=True, text=True)
    imports, headers, missing = [], [], []
    for line in (out.stdout + out.stderr).splitlines():
        if line.startswith("import "):
            imports.append(line.split()[1])
        elif line.startswith("header-import "):
            headers.append(line.split()[1])
        elif "not found" in line:
            missing.append(line.split("error:")[-1].strip())
    # The source itself: an authored `import M;` is the author's will even when
    # tcc skips it, and a commented-out one says what was worked around.
    text = open(src, encoding="utf-8", errors="replace").read()
    includes, disabled = [], []
    for line in text.splitlines():
        m = re.match(r"\s*import ([A-Za-z0-9_.]+)", line)
        if m and not line.lstrip().startswith("//"):
            imports.append(m.group(1))
            continue
        m = re.match(r'\s*#\s*include\s*[<"]([^">]+)[">]', line)
        if m and not line.lstrip().startswith("//"):
            includes.append(m.group(1))
            continue
        m = re.match(r"\s*//\s*(?:import ([A-Za-z0-9_.]+)|#\s*include\s*[<\"]([^\">]+)[\">])", line)
        if m:
            disabled.append(m.group(1) or m.group(2))
    return imports, headers, missing, includes, disabled


def header_names(name):
    """The header paths a module owns: `a.b` public -> a/b.h, private -> private/a/__b.h."""
    parts = name.split(".")
    own = "/".join(parts[:-1] + ["__" + parts[-1]]) if len(parts) > 1 else "__" + parts[-1]
    return ["/".join(parts) + ".h", "private/" + own + ".h"]


def main():
    args = sys.argv[1:]
    if len(args) < 1:
        print("usage: module_graph.py TCC [--flags FLAGS] [--dot|--mermaid]")
        return 1
    tcc = args[0]
    flags, fmt = [], "text"
    if "--flags" in args:
        flags = args[args.index("--flags") + 1].split()
    for f in ("--dot", "--mermaid"):
        if f in args:
            fmt = f.lstrip("-")
    sources = sorted(a for a in args[1:] if a.startswith("-") is False and a.endswith(".yc"))

    pairs = discover(sources)
    names = {n for _, n in pairs}
    # header path -> module: what an #include <h.h> asks for, whatever the build
    # has generated so far.
    by_header = {}
    for _, name in pairs:
        for h in header_names(name):
            by_header[h] = name
    edges = {}
    disabled = {}
    blocked = {}
    for src, name in pairs:
        imports, headers, missing, includes, off = deps(tcc, flags, src)
        hard = sorted({m for m in imports if m in names and m != name})
        soft = set(headers) | {by_header[h] for h in includes if h in by_header}
        soft = sorted(m for m in soft if m in names and m != name)
        edges[name] = (hard, soft)
        disabled[name] = sorted({by_header.get(o, o) for o in off if by_header.get(o, o) in names and by_header.get(o, o) != name})
        if missing:
            blocked[name] = missing

    # Tarjan's SCC: everything with more than one member is a cycle.
    graph = {}
    index, low, stack, on_stack, sccs = {}, {}, [], set(), []

    def visit(u):
        index[u] = low[u] = len(index)
        stack.append(u)
        on_stack.add(u)
        for v in graph.get(u, []):
            if v not in index:
                visit(v)
                low[u] = min(low[u], low[v])
            elif v in on_stack:
                low[u] = min(low[u], index[v])
        if low[u] == index[u]:
            comp = []
            while True:
                w = stack.pop()
                on_stack.discard(w)
                comp.append(w)
                if w == u:
                    break
            if len(comp) > 1:
                sccs.append(sorted(comp))

    def cycles(mode):
        """The cycles of the graph: "header" adds header edges, "off" the commented-out ones."""
        nonlocal index, low, stack, on_stack, sccs
        graph.clear()
        for n in names:
            hard, soft = edges[n]
            out = list(hard) + (soft if "header" in mode else [])
            if "off" in mode:
                out += disabled[n]
            graph[n] = sorted(set(out))
        index, low, stack, on_stack, sccs = {}, {}, [], set(), []
        for n in sorted(names):
            if n not in index:
                visit(n)
        return sccs

    sccs = cycles("header")
    latent = cycles("header+off") if not sccs else []

    if fmt == "dot":
        print("digraph modules {")
        for n in sorted(edges):
            hard, soft = edges[n]
            for v in hard:
                print(f'  "{n}" -> "{v}" [label="import"];')
            for v in soft:
                print(f'  "{n}" -> "{v}" [style=dashed label="header"];')
            for v in disabled[n]:
                print(f'  "{n}" -> "{v}" [style=dotted label="commented out"];')
        print("}")
    elif fmt == "mermaid":
        print("graph TD")
        for n in sorted(edges):
            hard, soft = edges[n]
            for v in hard:
                print(f"  {n} -->|import| {v}")
            for v in soft:
                print(f"  {n} -.->|header| {v}")
            for v in disabled[n]:
                print(f"  {n} -.-o|off| {v}")
    else:
        for n in sorted(edges):
            hard, soft = edges[n]
            parts = [f"imports {', '.join(hard)}"] if hard else []
            if soft:
                parts.append(f"through headers {', '.join(soft)}")
            print(f"{n}" + ("".join(f" -> {p}" for p in parts) if parts else " -> (none)"))
            if disabled[n]:
                print(f"  commented out: {', '.join(disabled[n])}")
    for m in sorted(blocked):
        print(f"\nunresolved includes in {m}:")
        for inc in blocked[m]:
            print(f"  {inc}")
    for comp in sccs:
        print("\ncycle:", ", ".join(comp))
        for n in comp:
            hard, soft = edges[n]
            inside = [v for v in hard + soft if v in comp]
            print(f"  {n} -> {', '.join(inside)}")
    for comp in latent:
        print("\ncycle once the commented-out imports are restored:", ", ".join(comp))
        for n in comp:
            out = [v for v in edges[n][0] + edges[n][1] + disabled[n] if v in comp]
            print(f"  {n} -> {', '.join(out)}")
    return 0 if not sccs else 1


sys.exit(main())
