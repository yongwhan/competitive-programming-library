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
    std::cout << std::count(result.bridge.begin(), result.bridge.end(), true) << '\n';
    for (std::size_t i = 0; i < m; ++i) {
        if (result.bridge[i]) std::cout << roads[i].first + 1 << ' ' << roads[i].second + 1 << '\n';
    }
}
