// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/static_range_minimum.hpp"

struct Query {
    int begin;
    int end;
    int index;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> values(n);
    for (auto& coin : values) std::cin >> coin;
    const auto largest = *std::max_element(values.begin(), values.end());

    std::vector<Query> active(q);
    std::vector<std::int64_t> missing(q, 1);
    for (int i = 0; i < q; ++i) {
        int a, b;
        std::cin >> a >> b;
        active[i] = {a - 1, b, i};
    }

    std::vector<int> rank(n + 1);
    for (std::int64_t low = 1; low <= largest && !active.empty(); low *= 2) {
        const auto high = 2 * low;
        std::vector<int> coins;
        std::vector<std::int64_t> sums{0};
        for (int i = 0; i < n; ++i) {
            if (low <= values[i] && values[i] < high) {
                coins.push_back(values[i]);
                sums.push_back(sums.back() + values[i]);
            }
            rank[i + 1] = static_cast<int>(coins.size());
        }
        if (coins.empty()) continue;
        const int bucket_maximum = *std::max_element(coins.begin(), coins.end());
        const cp::StaticRangeMinimum<int> minimum(std::move(coins));

        // Process all queries against one bucket at a time to keep its
        // rank, prefix sums, and minimum structure hot in cache.
        std::size_t remaining = 0;
        for (const auto query : active) {
            auto& reach = missing[query.index];
            if (reach < low) continue;
            const int left = rank[query.begin], right = rank[query.end];
            if (left != right) {
                if (reach < bucket_maximum && minimum.minimum(left, right) > reach) continue;
                // Using the smallest coin extends the reach past the bucket.
                reach += sums[right] - sums[left];
            }
            active[remaining++] = query;
        }
        active.resize(remaining);
    }

    for (const auto answer : missing) std::cout << answer << '\n';
}
