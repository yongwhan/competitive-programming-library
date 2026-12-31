"""Verify the Spring linear-workspace partition reconstruction."""
import argparse
from pathlib import Path
import subprocess
import tempfile


SOURCE = r"""
#include "dnc_dp_reference.h"
#include <cassert>
#include <iostream>
#include <random>

using namespace std;

template<class Cost>
void check(int n, const Cost& cost) {
    vector<vector<long long>> best(n+1, vector<long long>(n+1));
    vector<vector<int>> parent(n+1, vector<int>(n+1));
    for (int i = 1; i <= n; ++i) best[1][i] = cost(0,i);
    for (int g = 2; g <= n; ++g)
        for (int i = g; i <= n; ++i) {
            best[g][i] = best[g-1][g-1] + cost(g-1,i);
            parent[g][i] = g-1;
            for (int j = g; j < i; ++j) {
                const long long candidate = best[g-1][j] + cost(j,i);
                if (candidate < best[g][i]) {
                    best[g][i] = candidate;
                    parent[g][i] = j;
                }
            }
        }
    for (int g = 1; g <= n; ++g) {
        const auto ends = course_ref::reconstruct_monge_partition(n,g,cost);
        assert(ends.size() == static_cast<size_t>(g));
        int end = n;
        for (int layer = g; layer >= 1; --layer) {
            assert(ends[layer-1] == end);
            end = parent[layer][end];
        }
        assert(end == 0);
        int left = 0;
        long long value = 0;
        for (int right : ends) {
            assert(left < right && right <= n);
            value += cost(left,right);
            left = right;
        }
        assert(left == n && value == best[g][n]);
    }
}

int main() {
    check(1, [](int,int) { return 0LL; });
    auto indifferent = [](int,int) { return 0LL; };
    assert((course_ref::reconstruct_monge_partition(5,3,indifferent) == vector<int>{1,2,5}));
    vector<long long> trace{0,1,2,4,5,6};
    assert((course_ref::reconstruct_monge_partition(5,3,[&](int l,int r) {
        long long sum = trace[r]-trace[l];
        return sum*sum;
    }) == vector<int>{2,3,5}));

    for (int n = 1; n <= 8; ++n)
        for (int mask = 0; mask < (1 << n); ++mask) {
            vector<long long> prefix(n+1);
            for (int i = 0; i < n; ++i) prefix[i+1] = prefix[i] + (mask >> i & 1);
            check(n,[&](int l,int r) {
                long long sum = prefix[r]-prefix[l];
                return sum*sum;
            });
        }

    mt19937 rng(321);
    for (int trial = 0; trial < 700; ++trial) {
        int n = 1 + rng()%26;
        vector<vector<int>> u(n, vector<int>(n));
        for (int i = 0; i < n; ++i)
                for (int j = i+1; j < n; ++j) u[i][j] = u[j][i] = rng()%3;
        check(n,[&](int l,int r) {
            long long sum = 0;
            for (int i = l; i < r; ++i) for (int j = i+1; j < r; ++j) sum += u[i][j];
            return sum;
        });
    }

    const int n = 4000, g = 800;
    long long evaluations = 0;
    auto ends = course_ref::reconstruct_monge_partition(n,g,[&](int l,int r) {
        ++evaluations;
        return 1LL*(r-l)*(r-l-1)/2;
    });
    for (int i = 0; i < g; ++i) assert(ends[i] == 5*(i+1));
    const int longN = 200000;
    auto wide = course_ref::reconstruct_monge_partition(longN,2,[](int l,int r) {
        long long sum = 10000LL*(r-l);
        return sum*sum;
    });
    assert((wide == vector<int>{100000,longN}));
    cout << "1211 small inputs with exact witness agreement, two teaching traces and two scale cases; "
         << evaluations << " evaluated intervals on the 4000-by-800 instance\n";
}
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--release", action="store_true")
    args = parser.parse_args()
    reference = Path(__file__).resolve().parent / "overleaf-upload-95-plus/course/reference"
    flags = ["-O3"] if args.release else ["-O1", "-g", "-fsanitize=address,undefined"]
    with tempfile.TemporaryDirectory() as directory:
        cpp = Path(directory) / "check.cpp"
        binary = cpp.with_suffix("")
        cpp.write_text(SOURCE)
        for source in (cpp, reference / "test_dnc_dp_reference.cpp"):
            subprocess.run([args.compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                            *flags, "-I", str(reference), str(source), "-o", str(binary)],
                           check=True)
            subprocess.run([str(binary)], check=True)


if __name__ == "__main__":
    main()
