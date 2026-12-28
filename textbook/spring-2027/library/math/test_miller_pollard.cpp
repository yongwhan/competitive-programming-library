// Stress test for miller_pollard.h: primality exhaustive on small n,
// factorization vs trial division on random 40-bit numbers.
#include "miller_pollard.h"

#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>

using namespace cplib;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

static bool trial_prime(u64 n) {
    if (n < 2) return false;
    for (u64 d = 2; d * d <= n; d++)
        if (n % d == 0) return false;
    return true;
}

static std::vector<u64> trial_factorize(u64 n) {
    std::vector<u64> f;
    for (u64 d = 2; d * d <= n; d++)
        while (n % d == 0) { f.push_back(d); n /= d; }
    if (n > 1) f.push_back(n);
    return f;
}

int main() {
    std::mt19937_64 rng(31337);

    // Exhaustive small range
    for (u64 n = 0; n <= 30000; n++)
        expect(is_prime(n) == trial_prime(n), "is_prime vs trial (small)");

    // Known Carmichael numbers must be composite
    for (u64 n : {561ull, 1105ull, 1729ull, 2465ull, 2821ull, 6601ull, 8911ull, 41041ull, 825265ull})
        expect(!is_prime(n), "Carmichael number flagged composite");

    // Random 40-bit numbers: factorization vs trial division
    for (int it = 0; it < 120; it++) {
        u64 n = (rng() % ((1ull << 40) - 2)) + 2;  // 2 .. 2^40
        auto got = factorize(n);
        auto want = trial_factorize(n);
        expect(got == want, "factorize vs trial division (40-bit)");
        u64 prod = 1;
        for (u64 p : got) { expect(is_prime(p), "factor is prime"); prod *= p; }
        expect(prod == n, "factor product");
    }

    // Structured hard-ish cases: products of two close primes, prime powers
    std::vector<u64> primes;
    for (u64 n = 1000000; primes.size() < 20; n++)
        if (is_prime(n)) primes.push_back(n);
    for (size_t i = 0; i < primes.size(); i++)
        for (size_t j = i; j < primes.size(); j++) {
            u64 n = primes[i] * primes[j];
            auto got = factorize(n);
            expect(got.size() == 2 && got[0] == primes[i] && got[1] == primes[j],
                   "semiprime factorization");
        }
    expect(factorize(1) == std::vector<u64>{}, "factorize(1) empty");
    expect(factorize(1ull << 40) == std::vector<u64>(40, 2), "power of two");

    std::printf("OK\n");
    return 0;
}
