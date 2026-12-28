// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "geometry/nearest_manhattan.hpp"

namespace {

template<class Range>
void print_values(const Range& values) {
    bool first = true;
    for (const auto value : values) {
        if (!first) std::cout << ' ';
        std::cout << value;
        first = false;
    }
    std::cout << '\n';
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::cin >> n >> m;
    std::vector<std::pair<std::int64_t, std::int64_t>> reserved(n), free(m);
    for (auto& [x, y] : reserved) std::cin >> x >> y;
    for (auto& [x, y] : free) std::cin >> x >> y;
    const auto distances = cp::nearest_manhattan_distances(reserved, free);
    print_values(distances);
}
