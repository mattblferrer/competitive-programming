"""Prints templates together with everything they depend on, ready to paste below the header of new_file.cpp.

usage: python grab.py NAME [NAME ...]    (python grab.py edge_coloring | clip copies it on Windows)
(full example in _contest_docs.md)

NAME is any struct, function or alias in cpp_templates, e.g. edge_coloring or Poly. Each one comes out once, with its
doc comment and after what it uses, along with any #include or alias that new_file.cpp doesn't already have. The list
of what was printed goes to stderr, so it stays out of a pipe.

Dependencies come from the code: names defined in the same file, and names from other files listed in a "// NEEDS:"
comment. Examples that a comment only mentions (like Monoid for SegTree) are not included, so ask for them by name.
"""

import argparse
import difflib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SKIP = {"new_file.cpp", "stress_gen.cpp", "interactor.cpp"}  # whole programs, not templates
HEADER_LINE = re.compile(r"(#include|using |const |mt19937)")
TYPE = r"(?!return\b|else\b)[\w:<>,]+(?:<[^()]*>)?[\s*&]+"
STRUCT = re.compile(r"(?:struct|class)\s+(\w+)(?!.*;$)")
ALIAS = re.compile(r"using\s+(\w+)\s*=|(?:const\s+)?[\w:<>]+\s+(\w+)\s*[;={]")
FUNCTION = re.compile(TYPE + r"(\w+)\s*\((?!.*\);$)")
DECLARED = r"(?:\b(?!(?:return|else|case|throw)\b)\w+|\S>(?<! >)(?<! >>)) [&*]*"  # a type right before a name
PROTOTYPE = re.compile(r"(?:struct|class)\s+(\w+);$|" + TYPE + r"(\w+)\s*\(.*\);$")


class Block:
    """A top-level component: its doc comment and code, up to the next comment that follows a blank line."""

    def __init__(self, path, lines):
        self.path, self.lines = path, lines
        self.types, self.functions = [], []
        for line in lines:
            line = re.sub(r"^template <.*?>\s+(?=\w)", "", line)
            if m := STRUCT.match(line) or ALIAS.match(line):
                self.types.append(m[1] or m[m.lastindex])
            elif (m := FUNCTION.match(line)) and m[1] != "operator":
                self.functions.append(m[1])
        self.names = self.types + self.functions
        code = re.sub(r"//.*", "", "\n".join(lines))
        self.code = re.sub(r'"(\\.|[^"\\\n])*"', '""', code)

    def uses(self, name, is_type):
        """Whether the code uses the global name, and not a member, a method or a local variable called the same."""
        if not is_type and re.search(DECLARED + name + r"\s*[(,;={]", self.code):
            return False
        return re.search(r"(?<![\w.])(?<!->)(?<!::)" + name + (r"\b" if is_type else r"[(<]"), self.code)


def parse(path):
    """Returns (header lines that new_file.cpp doesn't have, blocks, names the file needs from other files)."""
    lines = path.read_text(encoding="utf-8").splitlines()
    shared = set((ROOT / "new_file.cpp").read_text(encoding="utf-8").splitlines())
    needs = re.findall(r"// NEEDS: (.*(?:\n// \(.*)?)", "\n".join(lines))
    needs = set(re.findall(r"\w+", re.sub(r"\(.*?\)|\babove\b", "", " ".join(needs))))
    if lines[0].startswith("// Contents"):
        lines = lines[lines.index(""):]
    end = 0
    for i, line in enumerate(lines):
        if HEADER_LINE.match(line):
            end = i + 1
        elif line and not line.startswith("//"):
            break
    header = [line for line in lines[:end] if HEADER_LINE.match(line) and line not in shared]
    blocks, prev = [[]], ""
    for line in lines[end:]:
        if line.startswith("//") and not prev:
            blocks.append([])
        prev = line
        m = PROTOTYPE.match(re.sub(r"^template <.*?>\s+", "", line))
        if not (m and m[m.lastindex] in needs) and not line.startswith("// NEEDS:"):
            blocks[-1].append(line)
    return header, [b for b in (Block(path, b) for b in blocks) if b.names], needs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="+", metavar="NAME")
    args = ap.parse_args()

    files = {p: parse(p) for p in sorted(ROOT.rglob("*.cpp")) if p.name not in SKIP}
    where = {}  # name -> the blocks defining it; overloads inside the block of another struct don't count
    for _, blocks, _ in files.values():
        for b in blocks:
            for name in b.names:
                where.setdefault(name, []).append(b)
    for name, blocks in where.items():
        where[name] = [b for b in blocks if b.names[0] == name] or blocks

    unknown = [name for name in args.names if name not in where]
    for name in unknown:
        close = difflib.get_close_matches(name.lower(), [n.lower() for n in where], 5, 0.5)
        hints = [n for n in where if n.lower() in close or name.lower() in n.lower()]
        print(f"no template named {name}" + (f"; close names: {', '.join(hints)}" if hints else ""), file=sys.stderr)
    if unknown:
        sys.exit(1)

    order, seen = [], set()

    def add(block):  # depth first, so that what a block uses comes out before it
        if id(block) in seen:
            return
        seen.add(id(block))
        _, blocks, needs = files[block.path]
        above = blocks[:blocks.index(block)]
        for name, defs in where.items():
            defs = [d for d in defs if d in above or name in needs]
            if defs and name not in block.names and block.uses(name, any(name in d.types for d in defs)):
                for d in defs:
                    add(d)
        order.append(block)

    for name in args.names:
        for block in where[name]:
            add(block)

    code = "\n".join(b.code for b in order)
    header = []
    for path in dict.fromkeys(b.path for b in order):
        for line in files[path][0]:
            alias = re.match(r"using (\w+) =", line)
            if line not in header and (not alias or re.search(rf"\b{alias[1]}\b", code)):
                header.append(line)
    header.sort(key=lambda line: not line.startswith("#include"))
    parts = ["\n".join(header)] if header else []
    print("\n\n".join(parts + ["\n".join(b.lines).strip("\n") for b in order]))
    for b in order:
        print(f"{b.path.relative_to(ROOT).as_posix()}: {', '.join(dict.fromkeys(b.names))}", file=sys.stderr)


if __name__ == "__main__":
    main()
