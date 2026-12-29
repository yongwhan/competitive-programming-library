// Stress test for sieve.h: exhaustive check vs trial division up to N.
#include "sieve.h"

#include <cstdio>
#include <cstdlib>

using namespace cplib;

static void expect(bool cond, const char* msg) {
    if (!cond) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        std::exit(1);
    }
}

int main() {
    const int N = 200000;
    Sieve sv(N);
    PrimeSieve prime_sv(N);

    for (int x = 2; x <= N; x++) {
        // smallest prime factor by trial division
        int spf = x;
        for (int d = 2; (long long)d * d <= x; d++)
            if (x % d == 0) { spf = d; break; }
        expect(sv.spf[x] == spf, "spf vs trial division");
        expect(sv.is_prime(x) == (spf == x), "is_prime vs trial division");
        expect(prime_sv.is_prime(x) == (spf == x), "PrimeSieve vs trial division");
    }

    // factorization reconstructs the number with prime factors in order
    for (int x = 1; x <= N; x++) {
        auto f = sv.factorize(x);
        long long prod = 1;
        int prev = 1;
        for (auto [p, e] : f) {
            expect(p > prev, "factor primes strictly increasing");
            expect(sv.is_prime(p), "factor is prime");
            prev = p;
            for (int i = 0; i < e; i++) prod *= p;
        }
        expect(prod == x, "factorization product");
    }

    // prime list sanity
    expect((int)sv.primes.size() == 17984, "pi(200000) == 17984");
    expect(prime_sv.count_primes() == 17984, "PrimeSieve pi(200000) == 17984");
    expect(sv.primes.front() == 2 && sv.primes.back() == 199999, "prime list endpoints");

    PrimeSieve empty(1);
    expect(empty.count_primes() == 0 && !empty.is_prime(1), "PrimeSieve n=1");

    std::printf("OK\n");
    return 0;
}
