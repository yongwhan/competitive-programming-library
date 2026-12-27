#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Measure elapsed time and peak RSS for checked contest-scale workloads."""

import argparse
import os
from pathlib import Path
import platform
import subprocess
import sys
import tempfile


WORKLOADS = ("boundary", "text-index", "xor", "flow", "dynamic-tree")


def run():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repetitions", type=int, default=3)
    parser.add_argument("workload", nargs="?", choices=WORKLOADS)
    args = parser.parse_args()
    if args.repetitions < 1:
        parser.error("--repetitions must be positive")
    if sys.platform not in ("darwin", "linux"):
        parser.error("peak RSS measurements require macOS or Linux")

    root = Path(__file__).resolve().parents[1]
    compiler = os.environ.get("CXX", "c++")
    flags = ["-std=c++17", "-O3", "-DNDEBUG", "-Wall", "-Wextra", "-Werror", "-pedantic"]
    print(platform.platform(), flush=True)
    print(subprocess.check_output([compiler, "--version"], text=True).splitlines()[0], flush=True)
    print(" ".join(flags), flush=True)
    with tempfile.TemporaryDirectory(prefix="cp-measure-") as temp:
        binary = Path(temp) / "contest_scale"
        subprocess.run([compiler, *flags, "-I", str(root / "include"),
                        str(root / "benchmarks/contest_scale.cpp"), "-o", str(binary)], check=True)
        for workload in (args.workload,) if args.workload else WORKLOADS:
            for _ in range(args.repetitions):
                pid = os.posix_spawn(str(binary), [str(binary), workload], os.environ)
                _, status, usage = os.wait4(pid, 0)
                if not os.WIFEXITED(status) or os.WEXITSTATUS(status) != 0:
                    raise RuntimeError(f"{workload}: workload failed")
                rss_bytes = usage.ru_maxrss * (1 if sys.platform == "darwin" else 1024)
                print(f"  peak RSS {rss_bytes / 1024 ** 2:.2f} MiB", flush=True)


if __name__ == "__main__":
    run()
