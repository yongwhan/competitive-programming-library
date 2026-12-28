// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> values(n);
    for (auto& value : values) std::cin >> value;
    auto sorted = values;
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    constexpr std::int64_t mod = 1'000'000'007;
    cp::FenwickTree counts(sorted.size());
    for (auto value : values) {
        const auto rank = std::lower_bound(sorted.begin(), sorted.end(), value) - sorted.begin();
        // Keep strictness by querying ranks below this value. The unreduced tree
        // sums fit in int64_t since there is one reduced contribution per index.
        counts.add(rank, (1 + counts.prefix_sum(rank)) % mod);
    }
    std::cout << counts.prefix_sum(sorted.size()) % mod << '\n';
}
