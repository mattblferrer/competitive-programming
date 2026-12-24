"""Runs a solution against a brute force on random tests (see stress_gen.cpp) until their outputs differ.

usage: python stress.py SOLUTION BRUTE GENERATOR [FIRST_SEED [LAST_SEED]] [--smallest] [--timeout SEC] [--eps EPS]
e.g.   python stress.py sol.cpp brute.py gen.cpp 1 500 --smallest    (full example in _contest_docs.md)

Each program is a .cpp file (compiled with g++ first), a .py file, or a command (quote it if it takes arguments);
the generator gets the seed as its last argument. Seeds FIRST..LAST are run in order (default 1..1000, only FIRST if
LAST is left out), stopping at the first failure with its input and both outputs. A run fails if the outputs differ,
or if the solution exits nonzero or takes longer than --timeout seconds. Outputs are compared token by token, so
whitespace doesn't matter; with --eps, numbers also match if their absolute or relative error is at most EPS.

--smallest doesn't stop at the first failure: it goes through all the seeds and shows the failing input with the fewest
tokens (inputs that can't beat the best one so far are skipped). Ctrl+C stops early and shows the best one found.
"""

import argparse
import os
import shlex
import subprocess
import sys
import tempfile
from pathlib import Path


def command(cmd, *extra):
    if os.name == "nt":  # Windows takes a command line string; shlex would eat the backslashes in paths
        return " ".join([cmd, *extra])
    return shlex.split(cmd) + list(extra)


def prepare(programs, folder):
    """Turns each program into a command, compiling the .cpp files side by side into folder."""
    cmds, jobs = [], []
    for i, prog in enumerate(programs):
        if prog.endswith(".cpp") and Path(prog).is_file():
            exe = str(Path(folder) / f"{i}.exe")
            jobs.append((prog, subprocess.Popen(["g++", "-std=c++20", "-O2", "-o", exe, prog])))
            cmds.append(f'"{exe}"')
        elif prog.endswith(".py") and Path(prog).is_file():
            cmds.append(f'"{sys.executable}" "{prog}"')
        else:
            cmds.append(prog)
    failed = [prog for prog, job in jobs if job.wait() != 0]
    if failed:
        sys.exit(f"error: {', '.join(failed)} did not compile")
    return cmds


def run(cmd, data, timeout):
    """Returns (what went wrong or None, stdout, stderr)."""
    try:
        p = subprocess.Popen(cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    except OSError as e:  # not found, or blocked by an antivirus
        sys.exit(f"\nerror: could not run {cmd}: {e}")
    try:
        out, err = p.communicate(data, timeout=timeout)
    except subprocess.TimeoutExpired:
        p.kill()
        out, err = p.communicate()
        return f"time limit exceeded ({timeout} s)", out, err
    return f"crashed (exit code {p.returncode})" if p.returncode else None, out, err


def same(a, b, eps):
    a, b = a.split(), b.split()
    if a == b or eps is None or len(a) != len(b):
        return a == b

    def close(x, y):
        try:
            return x == y or abs(float(x) - float(y)) <= eps * max(1.0, abs(float(y)))
        except ValueError:
            return False
    return all(map(close, a, b))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("solution")
    ap.add_argument("brute")
    ap.add_argument("generator")
    ap.add_argument("first", nargs="?", type=int)
    ap.add_argument("last", nargs="?", type=int)
    ap.add_argument("--smallest", action="store_true")
    ap.add_argument("--timeout", type=float, default=5.0)
    ap.add_argument("--eps", type=float)
    args = ap.parse_args()
    first, last = (1, 1000) if args.first is None else (args.first, args.first if args.last is None else args.last)
    with tempfile.TemporaryDirectory() as folder:
        sol, brute, gen = prepare([args.solution, args.brute, args.generator], folder)
        best = None  # the failure to show: (size, seed, what went wrong, sections to print)

        def test(seed):
            nonlocal best
            print(f"\rseed {seed} ", end="", flush=True)
            bad, data, err = run(command(gen, str(seed)), "", args.timeout)
            if bad:
                sys.exit(f"\nerror: the generator {bad}\n{err}")
            size = len(data.split()), len(data)
            if best and size >= best[0]:
                return
            bad, want, err = run(command(brute), data, None)
            if bad:
                sys.exit(f"\nerror: the brute force {bad}\n--- input ---\n{data.rstrip()}\n{err}")
            bad, got, err = run(command(sol), data, args.timeout)
            if bad or not same(got, want, args.eps):
                sections = ("input", data), ("solution", got), ("brute force", want), ("solution stderr", err)
                best = size, seed, bad or "wrong answer", sections

        try:
            for seed in range(first, last + 1):
                test(seed)
                if best and not args.smallest:
                    break
        except KeyboardInterrupt:
            print("stopped")
            if not best:
                sys.exit(130)
        if not best:
            print("OK")
            return
        _, seed, verdict, sections = best
        print(f"\rseed {seed} {verdict}" + (" (smallest failing input found)" if args.smallest else ""))
        for title, text in sections:
            if text.strip() or title != "solution stderr":
                print(f"--- {title} ---\n{text.rstrip()}")
        sys.exit(1)


if __name__ == "__main__":
    main()
