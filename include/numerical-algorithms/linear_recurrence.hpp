// SPDX-License-Identifier: MIT
#ifndef CP_LINEAR_RECURRENCE_HPP
#define CP_LINEAR_RECURRENCE_HPP
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "numerical-algorithms/modular_convolution.hpp"

namespace cp {
namespace recurrence_detail {
constexpr std::uint32_t mod = 998244353;

inline std::uint32_t negative(std::uint32_t x) { return x ? mod - x : 0; }

inline std::uint32_t inverse(std::uint32_t x) {
    std::uint64_t base = x, result = 1;
    for (auto e = mod - 2; e; e >>= 1, base = base * base % mod)
        if (e & 1) result = result * base % mod;
    return static_cast<std::uint32_t>(result);
}
} // namespace recurrence_detail

// Coefficient c[j] multiplies a[i-1-j]. All residues mod 998244353.
inline std::vector<std::uint32_t> find_linear_recurrence(
    const std::vector<std::uint32_t>& a) {
    using namespace recurrence_detail;
    std::vector<std::uint32_t> q{1}, previous{1};
    std::size_t order = 0, shift = 1;
    std::uint32_t inv_last = 1;
    for (std::size_t i = 0; i < a.size(); ++i, ++shift) {
        std::uint64_t error = a[i];
        for (std::size_t j = 1; j <= order; ++j)
            error = (error + std::uint64_t{q[j]} * a[i-j]) % mod;
        if (!error) continue;
        auto factor = negative(error * inv_last % mod);
        const bool grow = order <= i / 2;
        auto old = grow ? q : std::vector<std::uint32_t>{};
        const auto next_order = grow ? i + 1 - order : order;
        q.resize(next_order + 1);
        for (std::size_t j = 0; j < previous.size(); ++j)
            q[j+shift] = (q[j+shift] + std::uint64_t{factor} * previous[j]) % mod;
        if (grow) {
            previous = std::move(old);
            order = next_order;
            inv_last = inverse(error);
            shift = 0;
        }
    }
    for (std::size_t j = 0; j < order; ++j) q[j] = negative(q[j+1]);
    q.resize(order);
    return q;
}

// Bostan–Mori. initial.size() == c.size() and 2*c.size()+1 <= 2^23.
// The empty recurrence represents the zero sequence.
inline std::uint32_t linear_recurrence_term(
    const std::vector<std::uint32_t>& initial,
    const std::vector<std::uint32_t>& c, std::uint64_t k) {
    using namespace recurrence_detail;
    const auto d = c.size();
    assert(initial.size() == d && d < (std::size_t{1} << 22));
    if (k < d) return initial[k];
    if (!d) return 0;
    std::vector<std::uint32_t> q(d + 1, 1);
    for (std::size_t j = 0; j < d; ++j) q[j+1] = negative(c[j]);
    auto p = convolve_mod(initial, q);
    p.resize(d);
    while (k) {
        auto reflected = q;
        for (std::size_t j = 1; j <= d; j += 2)
            reflected[j] = negative(reflected[j]);
        auto numerator = convolve_mod(p, reflected);
        auto denominator = convolve_mod(q, reflected);
        for (std::size_t j = 0; j < d; ++j) p[j] = numerator[2*j + (k & 1)];
        for (std::size_t j = 0; j <= d; ++j) q[j] = denominator[2*j];
        k >>= 1;
    }
    return p[0];
}
} // namespace cp
#endif
