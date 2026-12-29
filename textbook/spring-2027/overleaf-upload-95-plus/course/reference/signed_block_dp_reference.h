#pragma once

#include "cht_reference.h"
#include <optional>
#include <vector>

namespace course_ref {

struct BlockPartition {
    std::vector<std::optional<long long>> cost;
    std::vector<int> parent;
};

// |a[i]|, |fee[i]| <= 10000 and 1 <= L <= R <= n <= 200000.
inline BlockPartition
signed_block_costs(const std::vector<int>& a, const std::vector<int>& fee,
                   int L, int R) {
    int n = static_cast<int>(a.size()), base = 1;
    while (base < n) base *= 2;
    std::vector<long long> prefix(n + 1);
    for (int i = 1; i <= n; ++i) prefix[i] = prefix[i - 1] + a[i - 1];

    std::vector<std::optional<DiscreteLiChaoMin>> hull(2 * base);
    auto open = [&](int j, long long cost) {
        // Leaf base+i-1 represents endpoint i.
        int left = base + j + L - 1;
        int right = base + std::min(n, j + R);
        for (; left < right; left /= 2, right /= 2) {
            auto insert = [&](int node) {
                if (!hull[node]) {
                    int width = base;
                    for (int ancestor = node; ancestor > 1; ancestor /= 2)
                        width /= 2;
                    // At depth d, width = base / 2^d.
                    int first = node * width - base + 1;
                    int last = std::min(n, first + width - 1);
                    hull[node].emplace(
                        std::vector<long long>(prefix.begin() + first,
                                               prefix.begin() + last + 1));
                }
                long long s = prefix[j];
                hull[node]->add(-2 * s, cost + s * s + fee[j], j);
            };
            if (left & 1) insert(left++);
            if (right & 1) insert(--right);
        }
    };

    std::vector<std::optional<long long>> dp(n + 1);
    std::vector<int> parent(n + 1, -1);
    dp[0] = 0;
    open(0, 0);
    for (int i = 1; i <= n; ++i) {
        long long s = prefix[i];
        for (int node = base + i - 1; node; node /= 2) {
            if (hull[node]) {
                auto [value, j] = hull[node]->query_choice(s);
                long long candidate = s * s + value;
                if (!dp[i] || std::pair(candidate, j) < std::pair(*dp[i], parent[i])) {
                    dp[i] = candidate;
                    parent[i] = j;
                }
            }
        }
        if (dp[i] && i + L <= n) open(i, *dp[i]);
    }
    return {std::move(dp), std::move(parent)};
}

}  // namespace course_ref
