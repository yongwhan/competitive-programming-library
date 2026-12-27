// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

#include "data-structures/lazy_segment_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t count, queries;
    if (!(std::cin >> count >> queries)) {
        return 0;
    }
    std::vector<std::int64_t> values(count);
    for (auto& value : values) {
        std::cin >> value;
    }
    constexpr auto identity = std::numeric_limits<std::int64_t>::max();
    const auto combine = [](std::int64_t a, std::int64_t b) { return std::min(a, b); };
    const auto map = [](std::int64_t delta, std::int64_t value, std::size_t length) {
        return length == 0 ? value : value + delta;
    };
    const auto compose = [](std::int64_t newer, std::int64_t older) { return newer + older; };
    cp::LazySegmentTree<std::int64_t, std::int64_t, decltype(combine), decltype(map), decltype(compose)>
        tree(values, identity, combine, map, compose);

    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t begin, end;
        std::cin >> type >> begin >> end;
        if (type == 0) {
            std::int64_t delta;
            std::cin >> delta;
            tree.apply(begin, end, delta);
        } else {
            std::cout << tree.fold(begin, end) << '\n';
        }
    }
}
