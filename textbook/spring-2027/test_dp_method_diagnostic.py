"""Check the teaching trace, every prefix parent, and reconstruction."""
import argparse
from pathlib import Path
import subprocess
import tempfile


SOURCE = r"""
#include "overleaf-upload-95-plus/course/reference/signed_exact_layers.h"
#include <cassert>
#include <iostream>
#include <random>

using namespace std;

void compare(const vector<int>& input) {
    int n = input.size();
    vector<long long> prefix(n + 1);
    for (int i = 1; i <= n; ++i) prefix[i] = prefix[i-1] + input[i-1];
    auto square = [](long long x) { return x*x; };

    const long long inf = 1LL << 62;
    vector<vector<pair<long long,int>>> oracle(n+1, vector<pair<long long,int>>(n+1, {inf,-1}));
    oracle[0][0] = {0,-1};
    for (int g = 1; g <= n; ++g)
        for (int i = g; i <= n; ++i)
            for (int j = g-1; j < i; ++j) {
                if (oracle[g-1][j].first == inf) continue;
                long long value = oracle[g-1][j].first + square(prefix[i]-prefix[j]);
                oracle[g][i] = min(oracle[g][i], pair(value,j));
            }
    vector<vector<int>> parent(n+1, vector<int>(n+1,-1));
    int expected_layer = 1, expected_end = 1;
    course_ref::signed_square_layers(input,n,[&](int g,int i,long long value,int j) {
        assert(g == expected_layer && i == expected_end);
        assert((oracle[g][i] == pair(value,j)));
        parent[g][i] = j;
        if (i == n) expected_end = ++expected_layer;
        else ++expected_end;
    });
    assert(expected_layer == n+1);
    for (int g = 1; g <= n; ++g) {
        int i = n;
        long long total = 0;
        for (int layer = g; layer > 0; --layer) {
            int j = parent[layer][i];
            assert(j >= 0 && j < i);
            total += square(prefix[i]-prefix[j]);
            i = j;
        }
        assert(i == 0 && total == oracle[g][n].first);
    }
}

int main() {
    const vector<int> trace{-3,1,-2,-2};
    compare(trace);
    const vector<long long> prefix{0,-3,-2,-4,-6};
    vector<pair<long long,int>> layer;
    course_ref::signed_square_layers(trace,2,[&](int g,int,long long value,int parent) {
        if (g == 2) layer.emplace_back(value,parent);
    });
    assert((layer == vector<pair<long long,int>>{{10,1},{8,2},{18,1}}));
    auto restricted = [&](int j) {
        return prefix[j]*prefix[j] + (prefix[4]-prefix[j])*(prefix[4]-prefix[j]);
    };
    assert(min(restricted(2),restricted(3)) == 20);

    // Correct exact-layer parents need not agree with earliest-first recovery.
    const vector<int> signed_ties{-2,1,-1,-1,-1};
    const vector<long long> signed_prefix{0,-2,-1,-2,-3,-4};
    const auto block = [&](int l,int r) {
        const long long sum = signed_prefix[r]-signed_prefix[l];
        return sum*sum;
    };
    vector<pair<int,int>> optimal;
    for (int a=1; a<4; ++a)
        for (int b=a+1; b<5; ++b)
            if (block(0,a)+block(a,b)+block(b,5)==6) optimal.emplace_back(a,b);
    assert((optimal == vector<pair<int,int>>{{1,4},{2,3},{2,4},{3,4}}));
    assert(block(0,1)+block(1,3)+block(3,5)==8);
    int last_cut=-1, middle_parent=-1;
    course_ref::signed_square_layers(signed_ties,3,[&](int g,int i,long long value,int j) {
        if (g==3 && i==5) {
            assert(value==6);
            last_cut=j;
        }
        if (g==2 && i==3) middle_parent=j;
    });
    assert(last_cut==3 && middle_parent==2);

    for (int n = 1, cases = 3; n <= 8; ++n, cases *= 3)
        for (int code = 0; code < cases; ++code) {
            int digits = code;
            vector<int> input(n);
            for (auto& x : input) { x = digits%3-1; digits /= 3; }
            compare(input);
        }
    mt19937 rng(321);
    for (int trial = 0; trial < 1000; ++trial) {
        vector<int> input(1+rng()%22);
        for (auto& x : input) x = int(rng()%20001)-10000;
        compare(input);
    }
    int n = 200000;
    vector<int> input(n, -10000);
    course_ref::signed_square_layers(input,2,[&](int g,int i,long long value,int j) {
        if (g == 2 && i == n) {
            assert(value == 2000000000000000000LL && j == n/2);
        }
    });
    cout << "10840 complete small tables, signed failure trace and a full-width regression\n";
}
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--release", action="store_true")
    args = parser.parse_args()
    root = Path(__file__).resolve().parent
    flags = ["-O3"] if args.release else ["-O1", "-g", "-fsanitize=address,undefined"]
    with tempfile.TemporaryDirectory() as directory:
        cpp = Path(directory) / "check.cpp"
        binary = cpp.with_suffix("")
        cpp.write_text(SOURCE)
        subprocess.run([args.compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                        *flags, "-I", str(root), str(cpp), "-o", str(binary)], check=True)
        subprocess.run([str(binary)], check=True)


if __name__ == "__main__":
    main()
