// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

#include "data-structures/segment_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    using Costs = std::pair<int, int>;
    const auto shifted = [](int position, int cost) {
        return Costs{cost - position, cost + position};
    };
    std::vector<Costs> values(n);
    for (int i = 0; i < n; ++i) {
        int price;
        std::cin >> price;
        values[i] = shifted(i, price);
    }
    constexpr int infinity = std::numeric_limits<int>::max();
    cp::SegmentTree minimum(values, Costs{infinity, infinity}, [](Costs a, Costs b) {
        return Costs{std::min(a.first, b.first), std::min(a.second, b.second)};
    });

    while (q--) {
        int kind, position;
        std::cin >> kind >> position;
        --position;
        if (kind == 1) {
            int price;
            std::cin >> price;
            minimum.set(position, shifted(position, price));
        } else {
            const auto from_left = minimum.fold(0, position + 1).first + position;
            const auto from_right = minimum.fold(position, n).second - position;
            std::cout << std::min(from_left, from_right) << '\n';
        }
    }
}
