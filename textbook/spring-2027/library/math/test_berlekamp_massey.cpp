// Stress test for berlekamp_massey.h: recover known recurrences (Fibonacci,
// Tribonacci, random k-step) and check the Kitamasa n-th term evaluation
// against direct iteration.
#include "berlekamp_massey.h"

#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>

using namespace cplib;

static const long long MOD = 998244353;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

// Iterate s[n] = sum coef[j]*s[n-1-j] from initial terms, return terms 0..n.
static std::vector<long long> iterate(const std::vector<long long>& coef,
                                      const std::vector<long long>& init, int n) {
    std::vector<long long> s(init.begin(), init.end());
    s.resize(std::max((size_t)n + 1, s.size()));
    for (int i = (int)init.size(); i <= n; i++) {
        long long v = 0;
        for (size_t j = 0; j < coef.size(); j++)
            v = (v + (__int128)coef[j] * s[i - 1 - j]) % MOD;
        s[i] = v;
    }
    s.resize(n + 1);
    return s;
}

int main() {
    std::mt19937_64 rng(9001);

    // Fibonacci
    {
        std::vector<long long> coef = {1, 1}, init = {0, 1};
        auto s = iterate(coef, init, 4000);
        std::vector<long long> prefix(s.begin(), s.begin() + 20);
        auto c = berlekamp_massey(prefix, MOD);
        expect(c == std::vector<long long>({1, 1}), "BM recovers Fibonacci recurrence");
        for (int it = 0; it < 200; it++) {
            int n = (int)(rng() % 4001);
            expect(linear_rec_kth(c, prefix, n, MOD) == s[n], "Fibonacci n-th term");
            expect(linear_rec(prefix, n, MOD) == s[n], "Fibonacci linear_rec");
        }
    }

    // Tribonacci
    {
        std::vector<long long> coef = {1, 1, 1}, init = {0, 0, 1};
        auto s = iterate(coef, init, 4000);
        std::vector<long long> prefix(s.begin(), s.begin() + 24);
        auto c = berlekamp_massey(prefix, MOD);
        expect(c == std::vector<long long>({1, 1, 1}), "BM recovers Tribonacci recurrence");
        for (int it = 0; it < 200; it++) {
            int n = (int)(rng() % 4001);
            expect(linear_rec_kth(c, prefix, n, MOD) == s[n], "Tribonacci n-th term");
        }
    }

    // Random k-step recurrences with random initial values
    for (int it = 0; it < 300; it++) {
        int k = (int)(rng() % 8) + 1;
        std::vector<long long> coef(k), init(k);
        for (auto& x : coef) x = (long long)(rng() % MOD);
        for (auto& x : init) x = (long long)(rng() % MOD);
        int n = (int)(rng() % 3000) + 2 * k + 6;
        auto s = iterate(coef, init, n);
        std::vector<long long> prefix(s.begin(), s.begin() + std::min<size_t>(s.size(), 2 * k + 6));
        auto c = berlekamp_massey(prefix, MOD);
        expect((int)c.size() <= k, "BM degree <= k");
        // The recovered (possibly shorter) recurrence must reproduce the sequence.
        expect(linear_rec_kth(c, prefix, n, MOD) == s[n], "random recurrence n-th term");
        expect(linear_rec_kth(c, prefix, n - 1, MOD) == s[n - 1], "random recurrence (n-1)-th term");
    }

    // Degenerate cases: all zeros, constants, geometric
    {
        std::vector<long long> zeros(10, 0);
        expect(berlekamp_massey(zeros, MOD).empty(), "all-zero sequence -> empty recurrence");
        expect(linear_rec(zeros, 12345, MOD) == 0, "all-zero evaluation");

        std::vector<long long> geo(12);
        long long v = 1;
        for (auto& x : geo) { x = v; v = v * 3 % MOD; }
        auto c = berlekamp_massey(geo, MOD);
        expect(c == std::vector<long long>({3}), "geometric recurrence");
        expect(linear_rec_kth(c, geo, 100, MOD) == bm_pow(3, 100, MOD), "geometric 100th term");
    }

    std::printf("OK\n");
    return 0;
}
