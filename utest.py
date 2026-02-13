#!/usr/bin/env python3
import subprocess
import sys
import os
import glob
import time

BUILD_MODES = ["Debug", "Release"]
UNIT_TARGETS = ["utcommon", "utsoa", "utaos"]

def find_executable(target: str) -> str | None:
    for mode in BUILD_MODES:
        path = f"/workspace/out/build/default/{target}/{mode}/{target}"
        if os.path.exists(path):
            return path
    return None

def run_test(executable: str, target: str) -> int:
    print(f"\n=== Ejecutando {target} ===")
    return subprocess.run([executable]).returncode

def cleanup_new_txt_files(before_files: set[str]):
    after_files = set(glob.glob("*.txt"))
    new_files = after_files - before_files
    for f in new_files:
        try:
            os.remove(f)
        except OSError:
            pass

def main():
    before = set(glob.glob("*.txt"))
    total_failures = 0
    for target in UNIT_TARGETS:
        exe = find_executable(target)
        if exe:
            total_failures += run_test(exe, target)
        else:
            print(f"No se encontró el ejecutable para: {target}")
    cleanup_new_txt_files(before)
    sys.exit(total_failures)

if __name__ == "__main__":
    main()
