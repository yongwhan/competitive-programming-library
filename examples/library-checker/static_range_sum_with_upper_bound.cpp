// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

namespace {
struct Query {
    std::size_t left, right;
    int ceiling;
    std::size_t id;
};
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<std::pair<int, std::size_t>> elements(n);
    for (std::size_t i = 0; i < n; ++i) {
        std::cin >> elements[i].first;
        elements[i].second = i;
    }
    std::vector<Query> queries(q);
    for (std::size_t i = 0; i < q; ++i) {
        auto& query = queries[i];
        std::cin >> query.left >> query.right >> query.ceiling;
        query.id = i;
    }
    std::sort(elements.begin(), elements.end());
    std::sort(queries.begin(), queries.end(), [](const Query& a, const Query& b) {
        return a.ceiling < b.ceiling;
    });

    cp::FenwickTree counts(n), sums(n);
    std::vector<std::pair<std::int64_t, std::int64_t>> answers(q);
    std::size_t next = 0;
    for (const auto& query : queries) {
        while (next < n && elements[next].first <= query.ceiling) {
            const auto [value, position] = elements[next++];
            counts.add(position, 1);
            sums.add(position, value);
        }
        answers[query.id] = {counts.range_sum(query.left, query.right), sums.range_sum(query.left, query.right)};
    }
    for (const auto& [count, sum] : answers) std::cout << count << ' ' << sum << '\n';
}
