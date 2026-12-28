// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> heights(n);
    for (auto& height : heights) std::cin >> height;
    std::vector<std::vector<std::pair<std::size_t, std::size_t>>> queries(n);
    for (std::size_t i = 0; i < q; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        queries[a - 1].emplace_back(b, i);
    }

    cp::FenwickTree visible(n);
    std::vector<std::size_t> skyline;
    std::vector<std::int64_t> answers(q);
    for (auto left = n; left-- > 0;) {
        // The new first building hides every previous record at most as tall.
        while (!skyline.empty() && heights[skyline.back()] <= heights[left]) {
            visible.add(skyline.back(), -1);
            skyline.pop_back();
        }
        skyline.push_back(left);
        visible.add(left, 1);
        for (const auto& [end, id] : queries[left]) {
            answers[id] = visible.prefix_sum(end);
        }
    }
    for (auto answer : answers) std::cout << answer << '\n';
}
