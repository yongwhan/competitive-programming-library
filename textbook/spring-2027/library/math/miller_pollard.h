#pragma once
// Deterministic Miller-Rabin for 64-bit integers + Pollard's rho (Floyd cycle
// with gcd batching omitted for clarity) factorization.
// C++17, header-only, no I/O.
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <vector>

namespace cplib {

using u64 = unsigned long long;
using u128 = __uint128_t;

inline u64 mp_mulmod(u64 a, u64 b, u64 m) { return (u64)((u128)a * b % m); }

inline u64 mp_powmod(u64 b, u64 e, u64 m) {
    u64 r = 1 % m;
    b %= m;
    while (e > 0) {
        if (e & 1) r = mp_mulmod(r, b, m);
        b = mp_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

// Deterministic for all n < 2^64 (witness set {2,3,5,7,11,13,17,19,23,29,31,37}).
inline bool is_prime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2ull, 3ull, 5ull, 7ull, 11ull, 13ull, 17ull, 19ull, 23ull, 29ull, 31ull, 37ull})
        if (n % p == 0) return n == p;
    u64 d = n - 1;
    int s = 0;
    while ((d & 1) == 0) d >>= 1, s++;
    for (u64 a : {2ull, 3ull, 5ull, 7ull, 11ull, 13ull, 17ull, 19ull, 23ull, 29ull, 31ull, 37ull}) {
        u64 x = mp_powmod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int i = 0; i < s - 1; i++) {
            x = mp_mulmod(x, x, n);
            if (x == n - 1) { composite = false; break; }
        }
        if (composite) return false;
    }
    return true;
}

// Returns a nontrivial factor of composite n > 1.
inline u64 pollard(u64 n) {
    if ((n & 1) == 0) return 2;
    for (u64 c = 1;; c++) {
        auto f = [&](u64 v) { return (mp_mulmod(v, v, n) + c) % n; };
        u64 x = 2, y = 2, d = 1;
        while (d == 1) {
            x = f(x);
            y = f(f(y));
            d = std::gcd(x > y ? x - y : y - x, n);
        }
        if (d != n) return d;
    }
}

inline void factor_rec(u64 n, std::vector<u64>& out) {
    if (n == 1) return;
    if (is_prime(n)) { out.push_back(n); return; }
    u64 d = pollard(n);
    factor_rec(d, out);
    factor_rec(n / d, out);
}

// Prime factorization with multiplicity, sorted ascending. factorize(1) = {}.
inline std::vector<u64> factorize(u64 n) {
    std::vector<u64> out;
    factor_rec(n, out);
    std::sort(out.begin(), out.end());
    return out;
}

}  // namespace cplib
