#!/usr/bin/env python3
"""Build and run the unit test(s) of this folder with the host C compiler (gcc, clang, cc or zig cc).

This folder is self-contained: 'UnitTest.h' and this script sit next to the test_*.c files.
The build information is read from the first lines of each test file (paths relative to this folder):
    // TEST-SOURCES: ../Driver.c ../../Other/Other.c     driver sources to compile with the test
    // TEST-INCLUDES: .. ../../Other                     include directories of the drivers
    // TEST-VARIANTS: -DSOME_MACRO                       optional, the test is also built with these macros
usage: python run_test.py [--cc gcc] [--verbose]
All the targets (ARM, RISC-V, big-endian...) are covered by Tests/Drivers/build_tests.py, which holds
the master copy of this file (this file and UnitTest.h are hardlinked in every driver Tests folder).
"""
import argparse
import glob
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
WARN = ["-std=gnu11", "-Wall", "-Wextra"]
WARN_CXX = ["-std=gnu++11", "-Wall", "-Wextra"]   # for the C++ tests (test_*.cpp)
CXX_OF = {"gcc": "g++", "clang": "clang++", "cc": "c++"}
DEFINES = ["-DUSE_GENERICS_DEFINED", "-DCHECK_NULL_PARAM"]


def find_root():
    d = HERE
    while True:
        if os.path.isdir(os.path.join(d, "Interfaces")) and os.path.isfile(os.path.join(d, "ErrorsDef.h")):
            return d
        up = os.path.dirname(d)
        if up == d:
            sys.exit("Embarque root (folder with Interfaces/ and ErrorsDef.h) not found above " + HERE)
        d = up


def parse_meta(path):
    meta = dict(sources=[], includes=[], variants=[[]])
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            if not line.startswith("//"):
                break
            if "TEST-SOURCES:" in line:
                meta["sources"] = line.split("TEST-SOURCES:", 1)[1].split()
            if "TEST-INCLUDES:" in line:
                meta["includes"] = line.split("TEST-INCLUDES:", 1)[1].split()
            if "TEST-VARIANTS:" in line:
                meta["variants"] = [[]] + [line.split("TEST-VARIANTS:", 1)[1].split()]
    return meta


def pick_compiler(wanted):
    for cc in ([wanted] if wanted else ["gcc", "clang", "cc"]):
        if shutil.which(cc):
            return [cc]
    if not wanted and shutil.which("zig"):
        return ["zig", "cc"]
    sys.exit("no C compiler found (gcc, clang, cc, zig)")


def cxx_of(cc):
    """C++ compiler that goes with the C compiler"""
    if cc[:2] == ["zig", "cc"]:
        return ["zig", "c++"]
    return [CXX_OF.get(cc[0], cc[0])]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--cc", default="")
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args()
    root, cc = find_root(), pick_compiler(a.cc)
    build = os.path.join(HERE, "_build")
    os.makedirs(build, exist_ok=True)
    failed = False
    for test in sorted(glob.glob(os.path.join(HERE, "test_*.c")) + glob.glob(os.path.join(HERE, "test_*.cpp"))):
        cpp = test.endswith(".cpp")
        meta = parse_meta(test)
        srcs = [test] + [os.path.normpath(os.path.join(HERE, s)) for s in meta["sources"]]
        inc = ["-I" + HERE, "-I" + os.path.join(root, "Interfaces"), "-I" + root, "-I" + os.path.join(root, "Drivers", "CAN controllers")]
        inc += ["-I" + os.path.normpath(os.path.join(HERE, d)) for d in meta["includes"]]
        for variant in meta["variants"]:
            name = os.path.splitext(os.path.basename(test))[0] + ("_variant" if variant else "")
            exe = os.path.join(build, name + (".exe" if os.name == "nt" else ""))
            p = subprocess.run((cxx_of(cc) + WARN_CXX if cpp else cc + WARN) + DEFINES + variant + inc + srcs + ["-o", exe, "-lm"], capture_output=True, text=True)
            log = (p.stdout or "") + (p.stderr or "")
            if p.returncode != 0:
                print("%-24s BUILD ERROR" % name)
                print(log)
                failed = True
                continue
            r = subprocess.run([exe], capture_output=True, text=True)
            lines = r.stdout.splitlines()
            ok = sum(1 for l in lines if l.startswith("  ok  :"))
            ko = sum(1 for l in lines if l.startswith("  FAIL:"))
            warn = sum(1 for l in log.splitlines() if " warning:" in l)
            good = r.returncode == 0 and ko == 0
            print("%-24s %s  %d/%d checks, %d warnings" % (name, "PASS" if good else "FAIL", ok, ok + ko, warn))
            if not good or a.verbose:
                print("\n".join(l for l in lines if a.verbose or not l.startswith("  ok  :")))
            failed = failed or not good
    print("RESULT:", "FAILED" if failed else "ALL PASSED")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
