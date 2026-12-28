#pragma once
// Number theoretic transform mod 998244353 (primitive root 3) and polynomial
// multiplication. Supports products of length up to 2^23.
// C++17, header-only, no I/O.
#include <algorithm>
#include <vector>

namespace cplib {

constexpr long long NTT_MOD = 998244353;

inline long long ntt_pow(long long b, long long e) {
    b %= NTT_MOD;
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * b % NTT_MOD;
        b = b * b % NTT_MOD;
        e >>= 1;
    }
    return r;
}

// In-place transform. Size is a power of two in [1, 2^23].
// Each input residue must be in [0, NTT_MOD).
inline void ntt(std::vector<long long>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        long long w = ntt_pow(3, (NTT_MOD - 1) / len);
        if (invert) w = ntt_pow(w, NTT_MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long wn = 1;
            for (int j = 0; j < len / 2; j++) {
                long long u = a[i + j], v = a[i + j + len / 2] * wn % NTT_MOD;
                a[i + j] = (u + v) % NTT_MOD;
                a[i + j + len / 2] = (u - v + NTT_MOD) % NTT_MOD;
                wn = wn * w % NTT_MOD;
            }
        }
    }
    if (invert) {
        long long ninv = ntt_pow(n, NTT_MOD - 2);
        for (auto& x : a) x = x * ninv % NTT_MOD;
    }
}

// Coefficients are reduced into [0, NTT_MOD).
// For nonempty inputs, a.size() + b.size() - 1 must be at most 2^23.
inline std::vector<long long> ntt_multiply(std::vector<long long> a, std::vector<long long> b) {
    if (a.empty() || b.empty()) return {};
    for (auto& x : a) { x %= NTT_MOD; if (x < 0) x += NTT_MOD; }
    for (auto& x : b) { x %= NTT_MOD; if (x < 0) x += NTT_MOD; }
    int rs = (int)a.size() + (int)b.size() - 1, n = 1;
    while (n < rs) n <<= 1;
    a.resize(n, 0);
    b.resize(n, 0);
    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % NTT_MOD;
    ntt(a, true);
    a.resize(rs);
    return a;
}

}  // namespace cplib
