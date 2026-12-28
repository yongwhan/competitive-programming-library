#pragma once
// Modular arithmetic helpers: modpow, extended gcd, modular inverse.
// C++17, header-only, no I/O.
#include <cstdint>
#include <tuple>

namespace cplib {

using i64 = long long;

// Returns (g, x, y) with a*x + b*y = g and |g| = gcd(|a|, |b|).
inline std::tuple<i64, i64, i64> extgcd(i64 a, i64 b) {
    if (b == 0) return {a, 1, 0};
    auto [g, x, y] = extgcd(b, a % b);
    return std::make_tuple(g, y, x - (a / b) * y);
}

// b^e mod m for e >= 0, m >= 1. Handles negative b. Safe for m up to ~9.2e18.
inline i64 modpow(i64 b, i64 e, i64 m) {
    b %= m;
    if (b < 0) b += m;
    i64 r = 1 % m;
    while (e > 0) {
        if (e & 1) r = (i64)((__int128)r * b % m);
        b = (i64)((__int128)b * b % m);
        e >>= 1;
    }
    return r;
}

// Inverse of a mod m (m >= 1). Requires gcd(a, m) == 1; returns -1 otherwise.
inline i64 modinv(i64 a, i64 m) {
    a %= m;
    if (a < 0) a += m;
    auto [g, x, y] = extgcd(a, m);
    (void)y;
    if (g != 1 && g != -1) return -1;
    i64 r = x % m;
    if (r < 0) r += m;
    return r;
}

// The following assume operands already reduced into [0, m).
inline i64 addmod(i64 a, i64 b, i64 m) { a += b; if (a >= m) a -= m; return a; }
inline i64 submod(i64 a, i64 b, i64 m) { a -= b; if (a < 0) a += m; return a; }
inline i64 mulmod(i64 a, i64 b, i64 m) { return (i64)((__int128)a * b % m); }

}  // namespace cplib
