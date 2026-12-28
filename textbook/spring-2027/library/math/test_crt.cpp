// Stress test for crt.h: brute-force scan over [0, lcm) for small moduli,
// plus congruence checks for large coprime moduli.
#include "crt.h"

#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>
#include <vector>

using namespace cplib;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

int main() {
    std::mt19937_64 rng(20240719);

    // Pairwise (general, possibly non-coprime) vs brute-force scan
    for (int it = 0; it < 50000; it++) {
        i64 m1 = (i64)(rng() % 30) + 1;
        i64 m2 = (i64)(rng() % 30) + 1;
        i64 r1 = (i64)(rng() % 101) - 50;
        i64 r2 = (i64)(rng() % 101) - 50;
        i64 L = std::lcm(m1, m2);
        i64 brute = -1;
        for (i64 x = 0; x < L; x++)
            if (((x - r1) % m1 + m1) % m1 == 0 && ((x - r2) % m2 + m2) % m2 == 0) {
                brute = x;
                break;
            }
        auto [x, l] = crt(r1, m1, r2, m2);
        if (brute < 0) {
            expect(x == -1 && l == 0, "crt reports no solution");
        } else {
            expect(l == L, "crt lcm");
            expect(x == brute, "crt value vs brute scan");
        }
    }

    // System of three congruences vs brute-force scan
    for (int it = 0; it < 5000; it++) {
        std::vector<i64> m(3), r(3);
        i64 L = 1;
        for (int i = 0; i < 3; i++) {
            m[i] = (i64)(rng() % 15) + 1;
            r[i] = (i64)(rng() % 61) - 30;
            L = std::lcm(L, m[i]);
        }
        i64 brute = -1;
        for (i64 x = 0; x < L; x++) {
            bool ok = true;
            for (int i = 0; i < 3; i++)
                if (((x - r[i]) % m[i] + m[i]) % m[i] != 0) { ok = false; break; }
            if (ok) { brute = x; break; }
        }
        auto [x, l] = crt(r, m);
        if (brute < 0) {
            expect(x == -1 && l == 0, "crt system reports no solution");
        } else {
            expect(l == L && x == brute, "crt system vs brute scan");
        }
    }

    // Large pairwise-coprime moduli: verify congruences and range
    const i64 P1 = 1000000007LL, P2 = 998244353LL;
    for (int it = 0; it < 5000; it++) {
        i64 r1 = (i64)(rng() % P1), r2 = (i64)(rng() % P2);
        auto [x, l] = crt(r1, P1, r2, P2);
        expect(l == P1 * P2, "large crt lcm");
        expect(x >= 0 && x < l, "large crt range");
        expect(x % P1 == r1 && x % P2 == r2, "large crt congruences");
    }

    std::printf("OK\n");
    return 0;
}
