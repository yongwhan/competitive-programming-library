// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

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
    std::vector<std::size_t> frequency(keys.size()), answers(q);
    std::size_t distinct = 0;
    const auto add = [&](std::size_t i) {
        if (frequency[ranks[i]]++ == 0) {
            ++distinct;
        }
    };
    const auto remove = [&](std::size_t i) {
        if (--frequency[ranks[i]] == 0) {
            --distinct;
        }
    };
    cp::mo_algorithm(n, queries, add, add, remove, remove,
                     [&](std::size_t id) { answers[id] = distinct; });
    for (auto answer : answers) {
        std::cout << answer << '\n';
    }
}
