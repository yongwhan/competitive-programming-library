// SPDX-License-Identifier: MIT
#include <algorithm>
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
    std::vector<int> values(n);
    for (auto& value : values) std::cin >> value;
    auto keys = values;
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());

    std::vector<std::vector<std::pair<std::size_t, std::size_t>>> queries(n);
    for (std::size_t i = 0; i < q; ++i) {
        std::size_t a, b;
        std::cin >> a >> b;
        queries[a - 1].emplace_back(b, i);
    }

    std::vector<std::size_t> first(keys.size(), n);
    cp::FenwickTree counts(n);
    std::vector<std::int64_t> answers(q);
    for (auto i = n; i-- > 0;) {
        const auto key = std::lower_bound(keys.begin(), keys.end(), values[i]) - keys.begin();
        auto& position = first[key];
        if (position != n) counts.add(position, -1);
        position = i;
        counts.add(i, 1);
        for (const auto& [end, id] : queries[i]) {
            answers[id] = counts.prefix_sum(end);
        }
    }
    for (auto answer : answers) std::cout << answer << '\n';
}
