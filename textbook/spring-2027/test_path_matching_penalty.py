"""Compare exact path matching against independent subset enumeration."""
import argparse
from pathlib import Path
import subprocess
import tempfile

parser = argparse.ArgumentParser()
parser.add_argument("--compiler", default="clang++")
parser.add_argument("--release", action="store_true")
args = parser.parse_args()
inc = Path(__file__).resolve().parent / "overleaf-upload-95-plus/course/reference"
program = r"""
#include "path_matching_penalty.h"
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
using namespace std;
using course_ref::exact_path_matching;

void verify_edges(const vector<long long>& weight, int k, long long expected) {
    auto edges = course_ref::exact_path_matching_edges(weight, k);
    assert(edges.size() == static_cast<size_t>(k));
    long long total = 0;
    int previous = -2;
    for (int i : edges) {
        assert(i >= 0 && i < static_cast<int>(weight.size()) && i > previous + 1);
        total += weight[i];
        previous = i;
    }
    assert(total == expected);
}

int verify(const vector<long long>& weight) {
    int n = static_cast<int>(weight.size());
    vector<long long> best((n+1)/2+1, LLONG_MAX);
    for (unsigned mask = 0; mask < (1u << n); ++mask) {
        if (mask & (mask << 1)) continue;
        long long sum = 0;
        int count = 0;
        for (int i = 0; i < n; ++i) if (mask & (1u << i)) {
            sum += weight[i];
            ++count;
        }
        best[count] = min(best[count], sum);
    }
    for (int k = 0; k < static_cast<int>(best.size()); ++k) {
        assert(exact_path_matching(weight, k) == best[k]);
        verify_edges(weight, k, best[k]);
        if (k >= 2) assert(2*best[k-1] <= best[k] + best[k-2]);
    }
    return static_cast<int>(best.size());
}

int main() {
    int checks = 0;
    for (int n = 0, cases = 1; n <= 8; ++n, cases *= 3) {
        vector<long long> weight(n);
        for (int mask = 0; mask < cases; ++mask) {
            int code = mask;
            for (auto& w : weight) { w = code % 3 - 1; code /= 3; }
            checks += verify(weight);
        }
    }
    mt19937 rng(68778);
    for (int trial = 0; trial < 1000; ++trial) {
        vector<long long> weight(rng()%14);
        for (auto& w : weight) w = static_cast<long long>(rng()%2000000001) - 1000000000;
        checks += verify(weight);
    }
    assert(exact_path_matching({5,-4,5}, 1) == -4);
    assert(exact_path_matching({5,-4,5}, 2) == 10);
    assert(exact_path_matching(vector<long long>(200000, 1000000000), 33333)
           == 33333000000000LL);
    assert(exact_path_matching(vector<long long>(200000, -1000000000), 100000)
           == -100000000000000LL);
    assert((course_ref::exact_path_matching_edges({2,2,2,2,2},2) == vector<int>{2,4}));
    assert((course_ref::exact_path_matching_edges({3,3,3,3,3},2) == vector<int>{2,4}));
    verify_edges(vector<long long>(200000, 1000000000), 33333, 33333000000000LL);
    verify_edges(vector<long long>(200000, -1000000000), 100000, -100000000000000LL);
    cout << checks << " value and witness comparisons and two 200,000-edge regressions passed\n";
}
"""
with tempfile.TemporaryDirectory() as temp:
    root = Path(temp)
    src, exe = root / "test.cpp", root / "test"
    src.write_text(program)
    flags = ["-O2"] if args.release else ["-O1", "-g", "-fsanitize=address,undefined",
                                         "-fno-sanitize-recover=all"]
    subprocess.run([args.compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                    *flags, "-I", str(inc), str(src), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True, timeout=90)
