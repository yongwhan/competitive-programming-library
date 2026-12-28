"""Verify the signed-block transfer task against literal quadratic DP."""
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
#include "signed_block_dp_reference.h"
#include <cassert>
#include <iostream>
#include <random>
using namespace std;
using course_ref::signed_block_costs;

vector<optional<long long>> direct(const vector<int>& a, const vector<int>& fee,
                                  int L, int R, vector<int>& parent) {
    int n = static_cast<int>(a.size());
    vector<optional<long long>> answer(n + 1);
    answer[0] = 0;
    for (int i = 1; i <= n; ++i) {
        long long sum = 0;
        for (int j = i - 1; j >= 0 && i - j <= R; --j) {
            sum += a[j];
            if (i - j < L || !answer[j]) continue;
            long long cost = *answer[j] + sum * sum + fee[j];
            if (!answer[i] || pair(cost, j) < pair(*answer[i], parent[i])) {
                answer[i] = cost;
                parent[i] = j;
            }
        }
    }
    return answer;
}

void check(const vector<int>& a, const vector<int>& fee, int L, int R) {
    int n = static_cast<int>(a.size());
    vector<int> parent(n + 1, -1);
    auto result = signed_block_costs(a, fee, L, R);
    assert(result.cost == direct(a, fee, L, R, parent));
    assert(result.parent == parent);
    if (!result.cost[n]) return;
    long long actual = 0;
    for (int i = n; i; ) {
        int j = result.parent[i];
        assert(j >= 0 && i - j >= L && i - j <= R);
        long long sum = 0;
        for (int k = j; k < i; ++k) sum += a[k];
        actual += sum * sum + fee[j];
        i = j;
    }
    assert(actual == *result.cost[n]);
}

int main() {
    using O = optional<long long>;
    assert(signed_block_costs({0,0,0,0}, {0,0,7,0}, 2, 2).cost
           == vector<O>({0,{},0,{},7}));
    assert(signed_block_costs({2,-2,3,-3,1}, {2,-1,5,-2,0}, 2, 3).cost
           == vector<O>({0,{},2,11,7,8}));
    auto expiry = signed_block_costs({1,1,1,2}, {14,10,15,15}, 1, 3);
    assert(expiry.cost == vector<O>({0,15,18,23,41}) && expiry.parent[4] == 1);
    check({0,0,0,0}, {0,0,0,0}, 1, 2);
    mt19937 rng(164321);
    int trials = 0;
    for (int n = 1, cases = 3; n <= 6; ++n, cases *= 3) {
        vector<int> a(n), fee(n);
        for (int mask = 0; mask < cases; ++mask) {
            int code = mask;
            for (int i = 0; i < n; ++i, code /= 3) {
                a[i] = code % 3 - 1;
                fee[i] = (mask + 2 * i) % 5 - 2;
            }
            for (int L = 1; L <= n; ++L) for (int R = L; R <= n; ++R) {
                check(a, fee, L, R);
                ++trials;
            }
        }
    }
    auto draw = [&](int bound) { return int(rng() % bound); };
    for (int t = 0; t < 2000; ++t) {
        int n = 1 + draw(100), L = 1 + draw(n), R = L + draw(n - L + 1);
        vector<int> a(n), fee(n);
        for (int& x : a) x = draw(20001) - 10000;
        for (int& x : fee) x = draw(20001) - 10000;
        check(a, fee, L, R);
        ++trials;
    }
    constexpr int n = 200000;
    {
        vector<int> a(n, 10000), fee(n, -10000);
        auto dp = signed_block_costs(a, fee, n, n).cost;
        assert(dp[n] == 4000000000000000000LL - 10000);
        for (int i = 1; i < n; ++i) assert(!dp[i]);
    }
    {
        vector<int> a(n, 10000), fee(n, -10000);
        auto dp = signed_block_costs(a, fee, 1, n).cost;
        for (int i = 1; i <= n; ++i)
            assert(dp[i] == i * 99990000LL);
    }
    {
        vector<int> a(n), fee(n, -10000);
        for (int i = 0; i < n; ++i) a[i] = i % 2 ? -10000 : 10000;
        auto dp = signed_block_costs(a, fee, 2, 3).cost;
        for (int i = 2; i <= n; ++i) {
            long long penalty = (i % 2) * 100000000LL;
            assert(dp[i] == penalty - (i / 2) * 10000LL);
        }
    }
    cout << trials << " signed-block oracle cases and three 200,000-element regressions passed\n";
}
"""
with tempfile.TemporaryDirectory() as dirname:
    root = Path(dirname)
    src, exe = root / "test.cpp", root / "test"
    src.write_text(program)
    flags = ["-O2"] if args.release else ["-O1", "-g", "-fsanitize=address,undefined",
                                         "-fno-sanitize-recover=all"]
    subprocess.run([args.compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                    *flags, "-I", str(inc), str(src), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True, timeout=120)
