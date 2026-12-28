// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "mathematics/grid_counting.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr std::uint32_t mod = 1'000'000'007;
    std::size_t n, m;
    std::cin >> n >> m;
    std::vector<std::pair<std::size_t, std::size_t>> traps(m);
    for (auto& [r, c] : traps) {
        std::cin >> r >> c;
        --r;
        --c;
    }
    std::cout << cp::sparse_grid_path_count<mod>(n, n, std::move(traps)) << '\n';
}
