// Stress test for modops.h: modpow vs naive, extgcd identity, modinv checks.
#include "modops.h"

#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <random>

using namespace cplib;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

int main() {
    std::mt19937_64 rng(12345);
    for (int it = 0; it < 20000; it++) {
        i64 m = (i64)(rng() % 1000000) + 1;
        i64 a = (i64)(rng() % 2000001) - 1000000;
        i64 e = (i64)(rng() % 60);

        // modpow vs naive repeated multiplication
        i64 base = ((a % m) + m) % m, want = 1 % m;
        for (i64 i = 0; i < e; i++) want = want * base % m;
        expect(modpow(a, e, m) == want, "modpow vs naive");

        // extgcd Bezout identity + gcd magnitude
        i64 b = (i64)(rng() % 2000001) - 1000000;
        auto [g, x, y] = extgcd(a, b);
        expect(a * x + b * y == g, "extgcd Bezout identity");
        expect(std::gcd(std::abs(a), std::abs(b)) == std::abs(g), "extgcd gcd value");

        // modinv
        i64 m2 = (i64)(rng() % 999998) + 2;
        i64 v = (i64)(rng() % (2 * m2)) - m2;  // possibly negative
        i64 inv = modinv(v, m2);
        i64 vr = ((v % m2) + m2) % m2;
        if (std::gcd(vr, m2) == 1) {
            expect(inv >= 0 && inv < m2, "modinv range");
            expect(vr * inv % m2 == 1 % m2, "modinv correctness");
        } else {
            expect(inv == -1, "modinv non-invertible returns -1");
        }

        // addmod / submod / mulmod on reduced operands
        i64 p = (i64)(rng() % m), q = (i64)(rng() % m);
        expect(addmod(p, q, m) == (p + q) % m, "addmod");
        expect(submod(p, q, m) == ((p - q) % m + m) % m, "submod");
        expect(mulmod(p, q, m) == (i64)((__int128)p * q % m), "mulmod");
    }

    // Fermat inverse cross-check with a big prime modulus
    const i64 P = 1000000007LL;
    for (int it = 0; it < 2000; it++) {
        i64 a = (i64)(rng() % (P - 1)) + 1;
        expect(modinv(a, P) == modpow(a, P - 2, P), "modinv vs Fermat");
    }

    std::printf("OK\n");
    return 0;
}
