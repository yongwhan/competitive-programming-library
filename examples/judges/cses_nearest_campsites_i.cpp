// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "geometry/nearest_manhattan.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::cin >> n >> m;
    std::vector<std::pair<std::int64_t, std::int64_t>> reserved(n), free(m);
    for (auto& [x, y] : reserved) std::cin >> x >> y;
    for (auto& [x, y] : free) std::cin >> x >> y;
    const auto distances = cp::nearest_manhattan_distances(reserved, free);
    std::cout << *std::max_element(distances.begin(), distances.end()) << '\n';
}
