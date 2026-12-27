// SPDX-License-Identifier: MIT

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count;
    std::cin >> count;
    std::vector<std::int64_t> values(count);
    for (auto& value : values) {
        std::cin >> value;
    }
    cp::FenwickTree remaining(std::vector<std::int64_t>(count, 1));
    for (std::size_t query = 0; query < count; ++query) {
        std::int64_t rank;
        std::cin >> rank;
        const auto position = *remaining.find_by_order(rank - 1);
        std::cout << values[position] << (query + 1 == count ? '\n' : ' ');
        remaining.add(position, -1);
    }
}
