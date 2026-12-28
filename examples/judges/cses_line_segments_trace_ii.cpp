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
    std::int64_t m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::int64_t> xs(m + 1);
    std::iota(xs.begin(), xs.end(), std::int64_t{0});
    cp::LiChaoTree upper(std::move(xs));
    while (n--) {
        std::int64_t x1, y1, x2, y2;
        std::cin >> x1 >> y1 >> x2 >> y2;
        const auto slope = (y2 - y1) / (x2 - x1);
        upper.add_segment(x1, x2 + 1, {-slope, slope * x1 - y1});
    }
    for (std::int64_t x = 0; x <= m; ++x) {
        const auto minimum = upper.minimum(x);
        std::cout << (minimum ? -*minimum : -1) << (x == m ? '\n' : ' ');
    }
}
