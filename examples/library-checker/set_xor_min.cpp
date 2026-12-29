// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

namespace {
struct Query { int type; std::uint32_t key; };
struct Node { std::size_t middle, low, high; std::uint32_t bit; };
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t q;
    if (!(std::cin >> q)) return 0;
    std::vector<Query> queries(q);
    std::vector<std::uint32_t> keys;
    for (auto& [type, key] : queries) {
        std::cin >> type >> key;
        if (type != 2) keys.push_back(key);
    }
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    if (keys.empty()) return 0;
    const auto index = [&](std::uint32_t key) {
        return static_cast<std::size_t>(std::lower_bound(keys.begin(), keys.end(), key) - keys.begin());
    };

    // Build only branching bits between sorted keys. Each child owns a contiguous interval.
    std::vector<Node> nodes;
    nodes.reserve(2 * keys.size() - 1);
    const auto build = [&](const auto& self, std::size_t begin, std::size_t end,
                           std::uint32_t bit) -> std::size_t {
        const auto current = nodes.size();
        nodes.push_back({begin, 0, 0, 0});
        if (end - begin == 1) return current;
        const auto difference = keys[begin] ^ keys[end - 1];
        while ((difference & bit) == 0) bit >>= 1;
        const auto boundary = keys[end - 1] & ~(bit - 1);
        const auto middle = index(boundary);
        const auto low = self(self, begin, middle, bit >> 1);
        const auto high = self(self, middle, end, bit >> 1);
        nodes[current] = {middle, low, high, bit};
        return current;
    };
    build(build, 0, keys.size(), std::uint32_t{1} << 29);

    cp::FenwickTree counts(keys.size());
    std::vector<bool> present(keys.size());
    std::int64_t size = 0;
    for (const auto [type, key] : queries) {
        if (type != 2) {
            const auto position = index(key);
            const bool insert = type == 0;
            if (present[position] != insert) {
                present[position] = insert;
                const auto delta = insert ? 1 : -1;
                counts.add(position, delta);
                size += delta;
            }
        } else {
            std::size_t current = 0;
            std::int64_t before = 0, after = size;
            while (nodes[current].bit != 0) {
                const auto [middle, low, high, bit] = nodes[current];
                const auto midpoint = counts.prefix_sum(middle);
                if (midpoint == before || ((key & bit) != 0 && midpoint != after)) {
                    current = high;
                    before = midpoint;
                } else {
                    current = low;
                    after = midpoint;
                }
            }
            std::cout << (keys[nodes[current].middle] ^ key) << '\n';
        }
    }
}
