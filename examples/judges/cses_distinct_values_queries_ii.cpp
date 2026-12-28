// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <set>
#include <utility>
#include <vector>

#include "data-structures/segment_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    using Occurrence = std::pair<int, std::size_t>;
    std::vector<int> values(n);
    std::vector<Occurrence> sorted(n);
    for (std::size_t i = 0; i < n; ++i) {
        std::cin >> values[i];
        sorted[i] = {values[i], i};
    }
    std::sort(sorted.begin(), sorted.end());
    std::vector<std::size_t> next_equal(n, n);
    for (std::size_t i = 1; i < n; ++i) {
        if (sorted[i - 1].first == sorted[i].first) {
            next_equal[sorted[i - 1].second] = sorted[i].second;
        }
    }
    std::set<Occurrence> positions(sorted.begin(), sorted.end());
    cp::SegmentTree next(next_equal, n, [](auto a, auto b) { return std::min(a, b); });

    while (q--) {
        int kind;
        std::size_t a;
        std::cin >> kind >> a;
        --a;
        if (kind == 1) {
            int value;
            std::cin >> value;
            if (value == values[a]) continue;
            const auto old = positions.find({values[a], a});
            const auto after = positions.erase(old);
            if (after != positions.begin()) {
                const auto before = std::prev(after);
                if (before->first == values[a]) {
                    next.set(before->second,
                             after != positions.end() && after->first == values[a] ? after->second : n);
                }
            }
            values[a] = value;
            const auto inserted = positions.emplace(value, a).first;
            const auto successor = std::next(inserted);
            next.set(a, successor != positions.end() && successor->first == value ? successor->second : n);
            if (inserted != positions.begin()) {
                const auto predecessor = std::prev(inserted);
                if (predecessor->first == value) next.set(predecessor->second, a);
            }
        } else {
            std::size_t b;
            std::cin >> b;
            std::cout << (next.fold(a, b) >= b ? "YES\n" : "NO\n");
        }
    }
}
