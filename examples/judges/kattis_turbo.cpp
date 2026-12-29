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
    if (!(std::cin >> count)) return 0;
    std::vector<std::size_t> position(count + 1);
    for (std::size_t index = 0; index < count; ++index) {
        std::size_t value;
        std::cin >> value;
        position[value] = index;
    }

    cp::FenwickTree active(std::vector<std::int64_t>(count, 1));
    std::size_t low = 1, high = count;
    for (std::size_t phase = 0; phase < count; ++phase) {
        const bool move_left = phase % 2 == 0;
        const auto index = position[move_left ? low++ : high--];
        const auto swaps = move_left ? active.prefix_sum(index) : active.range_sum(index + 1, count);
        std::cout << swaps << '\n';
        active.add(index, -1);
    }
}
