#pragma once
// Berlekamp-Massey: shortest linear recurrence of a sequence mod a prime,
// plus Kitamasa-style n-th term evaluation (x^n mod characteristic poly),
// O(d^2 log n). C++17, header-only, no I/O.
#include <cstddef>
#include <vector>

namespace cplib {

inline long long bm_pow(long long b, long long e, long long mod) {
    b %= mod;
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = (long long)((__int128)r * b % mod);
        b = (long long)((__int128)b * b % mod);
        e >>= 1;
    }
    return r;
}

// Shortest c with s[n] = sum_{j=0}^{d-1} c[j] * s[n-1-j] (mod prime `mod`)
// for all n >= d. Feed at least ~2*d terms for a degree-d recurrence.
inline std::vector<long long> berlekamp_massey(std::vector<long long> s, long long mod) {
    for (auto& x : s) { x %= mod; if (x < 0) x += mod; }
    std::vector<long long> ls, cur;
    long long lf = 0, ld = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        long long t = 0;
        for (int j = 0; j < (int)cur.size(); j++)
            t = (long long)((t + (__int128)cur[j] * s[i - 1 - j]) % mod);
        if ((s[i] - t) % mod == 0) continue;
        if (cur.empty()) {
            cur.resize(i + 1, 0);
            lf = i;
            ld = (s[i] - t + mod) % mod;
            continue;
        }
        long long k = (long long)((__int128)((s[i] - t + mod) % mod) * bm_pow(ld, mod - 2, mod) % mod);
        std::vector<long long> c(i - lf - 1, 0);
        c.push_back(k);
        for (int j = 0; j < (int)ls.size(); j++)
            c.push_back((long long)((__int128)(mod - ls[j]) * k % mod));
        if (c.size() < cur.size()) c.resize(cur.size(), 0);
        for (int j = 0; j < (int)cur.size(); j++)
            c[j] = (c[j] + cur[j]) % mod;
        if (i - lf + (long long)ls.size() >= (long long)cur.size()) {
            ls = cur;
            lf = i;
            ld = (s[i] - t + mod) % mod;
        }
        cur = c;
    }
    return cur;
}

// n-th term (0-indexed) of the sequence with recurrence c (as above) and
// initial terms s[0..d-1]. O(d^2 log n).
inline long long linear_rec_kth(const std::vector<long long>& c,
                                const std::vector<long long>& s0,
                                long long n, long long mod) {
    int d = (int)c.size();
    if (d == 0) return 0;
    std::vector<long long> s(s0.begin(), s0.begin() + d);
    for (auto& x : s) { x %= mod; if (x < 0) x += mod; }
    if (n < d) return s[(size_t)n];
    // Multiply polynomials of degree < d modulo x^d - c[0] x^{d-1} - ... - c[d-1].
    auto mulmodpoly = [&](const std::vector<long long>& a, const std::vector<long long>& b) {
        std::vector<long long> r(2 * d - 1, 0);
        for (int i = 0; i < d; i++) {
            if (a[i] == 0) continue;
            for (int j = 0; j < d; j++)
                r[i + j] = (long long)((r[i + j] + (__int128)a[i] * b[j]) % mod);
        }
        for (int i = 2 * d - 2; i >= d; i--) {
            long long v = r[i];
            if (v == 0) continue;
            r[i] = 0;
            for (int j = 0; j < d; j++)
                r[i - 1 - j] = (long long)((r[i - 1 - j] + (__int128)v * c[j]) % mod);
        }
        r.resize(d);
        return r;
    };
    std::vector<long long> res(d, 0), base(d, 0);
    res[0] = 1;
    if (d == 1) base[0] = ((c[0] % mod) + mod) % mod;
    else base[1] = 1;
    long long e = n;
    while (e > 0) {
        if (e & 1) res = mulmodpoly(res, base);
        base = mulmodpoly(base, base);
        e >>= 1;
    }
    long long ans = 0;
    for (int i = 0; i < d; i++)
        ans = (long long)((ans + (__int128)res[i] * s[i]) % mod);
    return ans;
}

// Convenience: infer the recurrence from the given prefix, then evaluate term n.
inline long long linear_rec(const std::vector<long long>& s, long long n, long long mod) {
    if (n < (long long)s.size()) {
        long long v = s[(size_t)n] % mod;
        if (v < 0) v += mod;
        return v;
    }
    std::vector<long long> c = berlekamp_massey(s, mod);
    return linear_rec_kth(c, s, n, mod);
}

}  // namespace cplib
