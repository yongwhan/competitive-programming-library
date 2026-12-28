// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

#include "data-structures/segment_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> rooms(n);
    for (auto& value : rooms) std::cin >> value;
    cp::SegmentTree capacity(rooms, 0, [](int a, int b) { return std::max(a, b); });
    for (std::size_t i = 0; i < q; ++i) {
        int needed;
        std::cin >> needed;
        const auto hotel = capacity.max_right(0, [&](int available) { return available < needed; });
        if (hotel != n) {
            rooms[hotel] -= needed;
            capacity.set(hotel, rooms[hotel]);
        }
        std::cout << (hotel == n ? 0 : hotel + 1) << (i + 1 == q ? '\n' : ' ');
    }
}
