// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

#include "graphs/biconnectivity.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::pair<std::size_t, std::size_t>> roads(m);
    for (auto& [a, b] : roads) {
        std::cin >> a >> b;
        --a;
        --b;
    }
    const auto result = cp::biconnectivity(n, roads);
    const auto count = std::count(result.articulation.begin(), result.articulation.end(), true);
    std::cout << count << '\n';
    bool first = true;
    for (std::size_t i = 0; i < n; ++i) {
        if (!result.articulation[i]) continue;
        if (!first) std::cout << ' ';
        std::cout << i + 1;
        first = false;
    }
    if (count != 0) std::cout << '\n';
}
