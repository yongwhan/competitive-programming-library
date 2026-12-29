#pragma once
// Linear sieve with smallest prime factor + factorization. O(n) build.
// C++17, header-only, no I/O.
#include <utility>
#include <vector>

namespace cplib {

// Odd-only primality sieve for large membership/counting tasks.  Unlike Sieve
// below, this does not retain smallest prime factors; vector<bool> keeps the
// n=1e8 Kattis Prime Sieve instance comfortably within the course memory cap.
struct PrimeSieve {
    int n;
    std::vector<bool> composite_odd;  // index x/2 represents odd x
    int prime_count;

    explicit PrimeSieve(int n_)
        : n(n_), composite_odd(n_ / 2 + 1, false), prime_count(n_ >= 2 ? 1 : 0) {
        for (long long p = 3; p * p <= n; p += 2) {
            if (composite_odd[p / 2]) continue;
            for (long long multiple = p * p; multiple <= n; multiple += 2 * p)
                composite_odd[multiple / 2] = true;
        }
        for (int x = 3; x <= n; x += 2)
            if (!composite_odd[x / 2]) ++prime_count;
    }

    bool is_prime(int x) const {
        if (x == 2) return n >= 2;
        return x >= 3 && x <= n && (x & 1) && !composite_odd[x / 2];
    }

    int count_primes() const { return prime_count; }
};

struct Sieve {
    int n;
    std::vector<int> spf;      // spf[x] = smallest prime factor of x (x >= 2)
    std::vector<int> primes;   // all primes <= n, increasing

    explicit Sieve(int n_) : n(n_), spf(n_ + 1, 0) {
        for (int i = 2; i <= n; i++) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
            }
            for (int p : primes) {
                if (p > spf[i] || (long long)p * i > n) break;
                spf[p * i] = p;
            }
        }
    }

    bool is_prime(int x) const { return x >= 2 && spf[x] == x; }

    // (prime, exponent) pairs, primes increasing. Requires 1 <= x <= n.
    std::vector<std::pair<int, int>> factorize(int x) const {
        std::vector<std::pair<int, int>> f;
        while (x > 1) {
            int p = spf[x], c = 0;
            while (x % p == 0) x /= p, c++;
            f.push_back({p, c});
        }
        return f;
    }
};

}  // namespace cplib
