// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/segment_tree.hpp"

struct PrefixSummary {
    std::int64_t sum, prefix;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    const auto single = [](std::int64_t value) {
        return PrefixSummary{value, std::max(std::int64_t{0}, value)};
    };
    std::vector<PrefixSummary> values(n);
    for (auto& entry : values) {
        std::int64_t value;
        std::cin >> value;
        entry = single(value);
    }
    cp::SegmentTree prefixes(values, PrefixSummary{0, 0}, [](PrefixSummary a, PrefixSummary b) {
        return PrefixSummary{a.sum + b.sum, std::max(a.prefix, a.sum + b.prefix)};
    });

    while (q--) {
        int kind;
        std::size_t a;
        std::cin >> kind >> a;
        if (kind == 1) {
            std::int64_t value;
            std::cin >> value;
            prefixes.set(a - 1, single(value));
        } else {
            std::size_t b;
            std::cin >> b;
            std::cout << prefixes.fold(a - 1, b).prefix << '\n';
        }
    }
}
