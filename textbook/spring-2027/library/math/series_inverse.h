#pragma once
#include "ntt.h"
#include <cassert>

namespace cplib {

// Return a^{-1} modulo x^length over the NTT field.
// 0 <= length <= 2^22, and a[0] is a unit when length > 0.
inline std::vector<long long> series_inverse(const std::vector<long long>& a,
                                             int length) {
    if (length == 0) return {};
    assert(!a.empty() && a[0] % NTT_MOD != 0);
    long long constant = (a[0] % NTT_MOD + NTT_MOD) % NTT_MOD;
    std::vector<long long> b{ntt_pow(constant, NTT_MOD - 2)};
    while ((int)b.size() < length) {
        int limit = std::min(length, 2 * (int)b.size());
        std::size_t take = std::min(a.size(), std::size_t(limit));
        std::vector<long long> prefix(a.begin(), a.begin() + take);
        auto correction = ntt_multiply(prefix, b);
        correction.resize(limit);
        for (auto& x : correction) if (x) x = NTT_MOD - x;
        correction[0] = (correction[0] + 2) % NTT_MOD;
        b = ntt_multiply(b, std::move(correction));
        b.resize(limit);
    }
    return b;
}
}  // namespace cplib
