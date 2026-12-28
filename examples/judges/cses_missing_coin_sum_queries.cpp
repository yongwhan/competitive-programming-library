// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

#include "data-structures/static_range_minimum.hpp"

struct CoinBucket {
    std::vector<int> rank;
    std::vector<std::int64_t> sums;
    cp::StaticRangeMinimum<int> minimum;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> values(n);
    for (auto& coin : values) std::cin >> coin;
    const auto largest = *std::max_element(values.begin(), values.end());

    std::vector<CoinBucket> buckets;
    for (std::int64_t low = 1; low <= largest; low *= 2) {
        std::vector<int> rank(n + 1), coins;
        std::vector<std::int64_t> sums{0};
        for (std::size_t i = 0; i < n; ++i) {
            if (low <= values[i] && values[i] < 2 * low) {
                coins.push_back(values[i]);
                sums.push_back(sums.back() + values[i]);
            }
            rank[i + 1] = static_cast<int>(coins.size());
        }
        if (!coins.empty()) {
            buckets.push_back({std::move(rank), std::move(sums), cp::StaticRangeMinimum<int>(std::move(coins))});
        }
    }

    while (q--) {
        std::size_t a, b;
        std::cin >> a >> b;
        --a;
        std::int64_t covered = 0;
        for (const auto& bucket : buckets) {
            const auto left = bucket.rank[a], right = bucket.rank[b];
            if (left == right) continue;
            if (bucket.minimum.minimum(left, right) > covered + 1) break;
            // After using the smallest coin in [low, 2*low), all
            // remaining coins in that bucket are within the new reach.
            covered += bucket.sums[right] - bucket.sums[left];
        }
        std::cout << covered + 1 << '\n';
    }
}
