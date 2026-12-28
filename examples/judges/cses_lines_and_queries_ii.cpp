// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>

#include "data-structures/li_chao_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::int64_t> xs(100'001);
    std::iota(xs.begin(), xs.end(), std::int64_t{0});
    cp::LiChaoTree upper(std::move(xs));
    while (n--) {
        int kind;
        std::int64_t value;
        std::cin >> kind >> value;
        if (kind == 1) {
            std::int64_t intercept, left, right;
            std::cin >> intercept >> left >> right;
            upper.add_segment(left, right + 1, {-value, -intercept});
        } else {
            const auto best = upper.minimum(value);
            if (best) {
                std::cout << -*best << '\n';
            } else {
                std::cout << "NO\n";
            }
        }
    }
}
