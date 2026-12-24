#!/usr/bin/env python3
"""Black-box tests for the Seat Booking command-line program.

Usage:  python run_tests.py [path-to-booking.exe]
Each case lives in tests/cases/NN_name.in (+ .out and .err expected files).
Cases with _a / _b suffixes are run one after another in the same temporary
directory, which allows testing save -> restart -> load.
"""
import os
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")


def find_exe(argv):
    if len(argv) > 1:
        return os.path.abspath(argv[1])
    candidates = [
        os.path.join(HERE, "..", "build", "booking.exe"),
        os.path.join(HERE, "..", "build", "booking"),
    ]
    for c in candidates:
        if os.path.exists(c):
            return os.path.abspath(c)
    sys.exit("booking executable not found; build it first or pass its path")


def normalize(text):
    return text.replace("\r\n", "\n").replace("\r", "\n")


def run_cmd(exe, inp, cwd):
    p = subprocess.run([exe], input=inp, text=True, capture_output=True,
                       cwd=cwd, encoding="utf-8", errors="replace")
    return p.returncode, normalize(p.stdout), normalize(p.stderr)


def read(path):
    with open(path, "r", encoding="utf-8", newline="") as f:
        return normalize(f.read())


def main():
    exe = find_exe(sys.argv)
    names = sorted(f[:-3] for f in os.listdir(CASES_DIR) if f.endswith(".in"))
    # group sessions: 06_save_reload_a, 06_save_reload_b -> same group
    groups = {}
    for n in names:
        base = n[:-2] if n.endswith(("_a", "_b", "_c")) else n
        groups.setdefault(base, []).append(n)
    passed = 0
    failed = 0
    work = os.path.join(HERE, "_work")
    for base in sorted(groups):
        sessions = sorted(groups[base])
        shutil.rmtree(work, ignore_errors=True)
        os.makedirs(work, exist_ok=True)
        ok = True
        details = []
        try:
            for s in sessions:
                inp = read(os.path.join(CASES_DIR, s + ".in"))
                exp_out = read(os.path.join(CASES_DIR, s + ".out"))
                exp_err = read(os.path.join(CASES_DIR, s + ".err"))
                code, out, err = run_cmd(exe, inp, work)
                if out != exp_out:
                    ok = False
                    details.append(f"  [{s}] stdout differs\n--- expected ---\n{exp_out}\n--- actual ---\n{out}")
                if err != exp_err:
                    ok = False
                    details.append(f"  [{s}] stderr differs\n--- expected ---\n{exp_err}\n--- actual ---\n{err}")
        finally:
            shutil.rmtree(work, ignore_errors=True)
        if ok:
            passed += 1
            print(f"PASS  {base}")
        else:
            failed += 1
            print(f"FAIL  {base}")
            print("\n".join(details))
    print(f"\n{passed} passed, {failed} failed")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
