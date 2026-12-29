// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

#include "numerical-algorithms/modular_convolution.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    constexpr std::uint32_t modulus = 998244353;
    using Entry = std::pair<std::size_t, std::size_t>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> pending;
    std::vector<std::vector<std::uint32_t>> factors;
    std::uint64_t constant = 1;
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t degree;
        std::cin >> degree;
        if (degree == 0) {
            std::uint32_t scalar;
            std::cin >> scalar;
            constant = constant * scalar % modulus;
        } else {
            pending.emplace(degree + 1, factors.size());
            factors.emplace_back(degree + 1);
            for (auto& coefficient : factors.back()) std::cin >> coefficient;
        }
    }

    // Combining small factors first avoids repeatedly multiplying a long prefix.
    while (pending.size() > 1) {
        const auto a = pending.top().second;
        pending.pop();
        const auto b = pending.top().second;
        pending.pop();
        auto first = std::move(factors[a]);
        auto second = std::move(factors[b]);
        factors[a] = cp::convolve_mod(first, second, modulus);
        pending.emplace(factors[a].size(), a);
    }
    if (pending.empty()) {
        std::cout << constant << '\n';
        return 0;
    }
    const auto& result = factors[pending.top().second];
    for (std::size_t i = 0; i < result.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << result[i] * constant % modulus;
    }
    std::cout << '\n';
}
