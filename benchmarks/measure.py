#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Measure elapsed time and peak RSS for checked contest-scale workloads."""

import argparse
import json
import os
from pathlib import Path
import platform
import subprocess
from statistics import median
import sys
import tempfile
from time import perf_counter


WORKLOADS = ("boundary", "text-index", "xor", "flow", "dynamic-tree",
             "wide-bfs", "collinear-hull", "periodic-suffixes", "equal-rmq",
             "deep-flow", "long-shared-prefixes", "cocircular-grid", "dense-apsp",
             "dominated-dijkstra", "duplicate-matching", "persistent-histories",
             "grid-manhattan-mst", "random-suffixes")


def cpu_model():
    if sys.platform == "darwin":
        return subprocess.check_output(["sysctl", "-n", "machdep.cpu.brand_string"], text=True).strip()
    cpuinfo = Path("/proc/cpuinfo")
    if cpuinfo.is_file():
        for line in cpuinfo.read_text(encoding="utf-8").splitlines():
            label, _, value = line.partition(":")
            if label.strip() == "model name":
                return value.strip()
    return platform.machine()


def regression(baseline, current, maximum):
    old = baseline["medians"]
    for workload, results in current.items():
        if workload not in old:
            raise ValueError(f"baseline omits {workload}")
        for metric, value in results.items():
            reference = old[workload][metric]
            if not 0 < reference < float("inf"):
                raise ValueError(f"{workload}: invalid baseline {metric}")
            if value > maximum * reference:
                print(f"{workload}: {metric} regression {value / reference:.2f}x "
                      f"exceeds {maximum:g}x", file=sys.stderr)
                return True
    return False


def run():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repetitions", type=int, default=3)
    parser.add_argument("--json", type=Path, help="write measured metadata, samples and medians")
    parser.add_argument("--baseline", type=Path, help="compare with an earlier JSON from the same host")
    parser.add_argument("--max-ratio", type=float, default=2.0, help="allowed median slowdown or RSS increase")
    parser.add_argument("workload", nargs="?", choices=WORKLOADS)
    args = parser.parse_args()
    if args.repetitions < 1:
        parser.error("--repetitions must be positive")
    if not 1 <= args.max_ratio < float("inf"):
        parser.error("--max-ratio must be finite and at least 1")
    if sys.platform not in ("darwin", "linux"):
        parser.error("peak RSS measurements require macOS or Linux")

    root = Path(__file__).resolve().parents[1]
    compiler = os.environ.get("CXX", "c++")
    flags = ["-std=c++17", "-O3", "-DNDEBUG", "-Wall", "-Wextra", "-Werror", "-pedantic"]
    environment = {
        "platform": platform.platform(),
        "cpu": cpu_model(),
        "compiler": subprocess.check_output([compiler, "--version"], text=True).splitlines()[0],
        "flags": flags,
    }
    for key, value in environment.items():
        print(key, value, flush=True)
    baseline = json.loads(args.baseline.read_text(encoding="utf-8")) if args.baseline else None
    if baseline and baseline["environment"] != environment:
        parser.error("baseline compiler, flags, CPU, and platform must match")
    samples = {}
    with tempfile.TemporaryDirectory(prefix="cp-measure-") as temp:
        binary = Path(temp) / "contest_scale"
        subprocess.run([compiler, *flags, "-I", str(root / "include"),
                        str(root / "benchmarks/contest_scale.cpp"), "-o", str(binary)], check=True)
        for workload in (args.workload,) if args.workload else WORKLOADS:
            samples[workload] = []
            for _ in range(args.repetitions):
                started = perf_counter()
                pid = os.posix_spawn(str(binary), [str(binary), workload], os.environ)
                _, status, usage = os.wait4(pid, 0)
                if not os.WIFEXITED(status) or os.WEXITSTATUS(status) != 0:
                    raise RuntimeError(f"{workload}: workload failed")
                elapsed_ms = (perf_counter() - started) * 1_000
                rss_bytes = usage.ru_maxrss * (1 if sys.platform == "darwin" else 1024)
                rss_mib = rss_bytes / 1024 ** 2
                samples[workload].append({"elapsed_ms": elapsed_ms, "rss_mib": rss_mib})
                print(f"  process elapsed {elapsed_ms:.2f} ms, peak RSS {rss_mib:.2f} MiB", flush=True)

    medians = {
        name: {metric: median(sample[metric] for sample in trials) for metric in trials[0]}
        for name, trials in samples.items()
    }
    if args.json:
        sys.path.insert(0, str(root / "tools"))
        from build_identity import source_commit
        data = {"commit": source_commit(), "environment": environment, "samples": samples, "medians": medians}
        args.json.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
    if baseline and regression(baseline, medians, args.max_ratio):
        raise SystemExit(1)


if __name__ == "__main__":
    run()
