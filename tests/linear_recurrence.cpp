// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdint>
#include <random>
#include <vector>

#include "numerical-algorithms/linear_recurrence.hpp"

namespace {

constexpr std::uint32_t mod = 998244353;

void test_linear_recurrence() {
    assert(cp::find_linear_recurrence({}).empty());
    assert(cp::find_linear_recurrence({0, 0, 0}).empty());
    assert(cp::linear_recurrence_term({}, {}, 1'000'000'000'000'000'000ULL) == 0);
    assert((cp::find_linear_recurrence({0, 1, 1, 2, 3, 5, 8}) ==
            std::vector<std::uint32_t>{1, 1}));
    assert((cp::find_linear_recurrence({1, 0, 0, 0}) ==
            std::vector<std::uint32_t>{0}));
    assert(cp::linear_recurrence_term({1, 6}, {0, 0}, 10) == 0);
    assert(cp::linear_recurrence_term({9}, {mod - 1}, 1'000'000'000'000'000'001ULL) == mod - 9);
}

void test_linear_recurrence_against_dp() {
    std::mt19937 random(76234);
    for (int trial = 0; trial < 280; ++trial) {
        const std::size_t d = 1 + random() % 50;
        std::vector<std::uint32_t> initial(d), c(d);
        for (auto& x : initial) x = random() % mod;
        for (auto& x : c) x = random() % mod;
        if (trial % 3 == 0) c.back() = 0;

        auto sequence = initial;
        for (std::size_t i = d; i < 4*d + 55; ++i) {
            std::uint64_t next = 0;
            for (std::size_t j = 0; j < d; ++j)
                next = (next + std::uint64_t{c[j]} * sequence[i-1-j]) % mod;
            sequence.push_back(static_cast<std::uint32_t>(next));
        }
        const auto inferred = cp::find_linear_recurrence({sequence.begin(), sequence.begin() + 2*d});
        const std::vector<std::uint32_t> inferred_initial(
            sequence.begin(), sequence.begin() + inferred.size());
        assert(inferred.size() <= d);
        for (auto k : {std::size_t{0}, d-1, d, sequence.size()-1}) {
            assert(cp::linear_recurrence_term(initial, c, k) == sequence[k]);
            assert(cp::linear_recurrence_term(inferred_initial, inferred, k) == sequence[k]);
        }
    }
}

} // namespace

int main() {
    test_linear_recurrence();
    test_linear_recurrence_against_dp();
}
