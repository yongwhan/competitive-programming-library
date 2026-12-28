// SPDX-License-Identifier: MIT
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/permutation_counting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::uint32_t mod = 1'000'000'007;
    std::size_t t, max_cards = 0;
    std::cin >> t;
    std::vector<std::array<std::size_t, 3>> cases(t);
    for (auto& [n, a, b] : cases) {
        std::cin >> n >> a >> b;
        max_cards = std::max(max_cards, n);
    }
    const cp::ComparisonGameCounts<mod> game(max_cards);
    for (const auto& [n, a, b] : cases) std::cout << game.count(n, a, b) << '\n';
}
