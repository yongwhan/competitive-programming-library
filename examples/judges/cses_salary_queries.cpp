// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> pay(n);
    for (auto& value : pay) std::cin >> value;
    auto keys = pay;
    struct Operation { char kind; int a, b; };
    std::vector<Operation> operations(q);
    for (auto& [kind, a, b] : operations) {
        std::cin >> kind >> a >> b;
        if (kind == '!') keys.push_back(b);
    }
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());

    cp::FenwickTree counts(keys.size());
    const auto rank = [&](int value) {
        return static_cast<std::size_t>(std::lower_bound(keys.begin(), keys.end(), value) - keys.begin());
    };
    for (auto value : pay) counts.add(rank(value), 1);

    for (const auto& [kind, a, b] : operations) {
        if (kind == '!') {
            auto& value = pay[a - 1];
            counts.add(rank(value), -1);
            counts.add(rank(b), 1);
            value = b;
        } else {
            const auto end = std::upper_bound(keys.begin(), keys.end(), b) - keys.begin();
            std::cout << counts.range_sum(rank(a), end) << '\n';
        }
    }
}
