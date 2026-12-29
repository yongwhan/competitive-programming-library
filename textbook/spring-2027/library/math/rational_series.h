#pragma once
#include "ntt.h"
#include <cassert>
#include <cstdint>
#include <utility>

namespace cplib {

// The numerator may be empty. q[0] must be nonzero modulo NTT_MOD.
// Both input arrays have length at most 2^22.
inline long long rational_coefficient(std::vector<long long> p,
                                      std::vector<long long> q,
                                      std::uint64_t index) {
    assert(!q.empty() && q[0] % NTT_MOD != 0);
    auto normalize = [](auto& a) {
        for (auto& x : a) {
            x %= NTT_MOD;
            if (x < 0) x += NTT_MOD;
        }
    };
    normalize(p);
    normalize(q);
    auto parity = [](const auto& a, int bit) {
        std::vector<long long> out;
        for (std::size_t i = bit; i < a.size(); i += 2) out.push_back(a[i]);
        return out;
    };
    while (index && !p.empty()) {
        auto negative = q;
        for (std::size_t i = 1; i < q.size(); i += 2)
            if (negative[i]) negative[i] = NTT_MOD - negative[i];
        p = parity(ntt_multiply(std::move(p), negative), index & 1);
        q = parity(ntt_multiply(std::move(q), std::move(negative)), 0);
        index >>= 1;
    }
    return p.empty() ? 0 : p[0] * ntt_pow(q[0], NTT_MOD - 2) % NTT_MOD;
}

// lag[j] multiplies a[i-j-1]. initial has the same positive length as lag.
// At most 2^22-1 lags. Signed input coefficients are accepted.
inline long long recurrence_coefficient(const std::vector<long long>& initial,
                                        const std::vector<long long>& lag,
                                        std::uint64_t index) {
    assert(!lag.empty() && initial.size() == lag.size());
    std::vector<long long> q(lag.size() + 1);
    q[0] = 1;
    for (std::size_t i = 0; i < lag.size(); ++i)
        q[i + 1] = -(lag[i] % NTT_MOD);
    auto p = ntt_multiply(initial, q);
    p.resize(lag.size());
    return rational_coefficient(std::move(p), std::move(q), index);
}

}  // namespace cplib
