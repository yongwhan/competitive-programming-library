#pragma once
// Double polynomial rolling hash with randomized bases (anti-anti-hash).
// Bases are chosen once per process; hashes from different StrHash objects
// in the same run are comparable.
// C++17, header-only, no I/O.
#include <chrono>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace cplib {

struct StrHash {
    static constexpr long long M1 = 1000000007LL;
    static constexpr long long M2 = 998244353LL;

    static std::pair<long long, long long> bases() {
        static const std::pair<long long, long long> b = [] {
            std::mt19937_64 rng(
                (unsigned long long)std::chrono::steady_clock::now().time_since_epoch().count());
            long long b1 = (long long)(rng() % (M1 - 600)) + 300;
            long long b2 = (long long)(rng() % (M2 - 600)) + 300;
            return std::make_pair(b1, b2);
        }();
        return b;
    }

    std::vector<long long> h1, h2, p1, p2;

    explicit StrHash(const std::string& s) {
        auto [b1, b2] = bases();
        int n = (int)s.size();
        h1.assign(n + 1, 0); h2.assign(n + 1, 0);
        p1.assign(n + 1, 1); p2.assign(n + 1, 1);
        for (int i = 0; i < n; i++) {
            h1[i + 1] = (h1[i] * b1 + (unsigned char)s[i]) % M1;
            h2[i + 1] = (h2[i] * b2 + (unsigned char)s[i]) % M2;
            p1[i + 1] = p1[i] * b1 % M1;
            p2[i + 1] = p2[i] * b2 % M2;
        }
    }

    // Hash of the half-open range s[l, r), 0 <= l <= r <= n.
    std::pair<long long, long long> get(int l, int r) const {
        long long x1 = (h1[r] - h1[l] * p1[r - l]) % M1;
        if (x1 < 0) x1 += M1;
        long long x2 = (h2[r] - h2[l] * p2[r - l]) % M2;
        if (x2 < 0) x2 += M2;
        return {x1, x2};
    }

    // s[l1, r1) == s[l2, r2) (probabilistically; error ~ 1/(M1*M2)).
    bool same(int l1, int r1, int l2, int r2) const {
        return r1 - l1 == r2 - l2 && get(l1, r1) == get(l2, r2);
    }
};

}  // namespace cplib
