// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/fenwick_tree.hpp"
#include "data-structures/mo_algorithm.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) {
        return 0;
    }
    std::vector<int> values(n);
    for (auto& value : values) {
        std::cin >> value;
    }
    auto keys = values;
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    std::vector<std::size_t> ranks(n);
    for (std::size_t i = 0; i < n; ++i) {
        ranks[i] = std::lower_bound(keys.begin(), keys.end(), values[i]) - keys.begin();
    }

    std::vector<cp::MoQuery> queries(q);
    for (auto& query : queries) {
        std::cin >> query.begin >> query.end;
    }
    std::vector<std::int64_t> answers(q);
    cp::FenwickTree frequency(keys.size());
    std::int64_t inversions = 0, count = 0;
    cp::mo_algorithm(n, queries,
        [&](std::size_t i) {
            inversions += frequency.prefix_sum(ranks[i]);
            frequency.add(ranks[i], 1);
            ++count;
        },
        [&](std::size_t i) {
            inversions += count - frequency.prefix_sum(ranks[i] + 1);
            frequency.add(ranks[i], 1);
            ++count;
        },
        [&](std::size_t i) {
            inversions -= frequency.prefix_sum(ranks[i]);
            frequency.add(ranks[i], -1);
            --count;
        },
        [&](std::size_t i) {
            inversions -= count - frequency.prefix_sum(ranks[i] + 1);
            frequency.add(ranks[i], -1);
            --count;
        },
        [&](std::size_t id) { answers[id] = inversions; });
    for (auto answer : answers) {
        std::cout << answer << '\n';
    }
}
