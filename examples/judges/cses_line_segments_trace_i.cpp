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
        std::int64_t left_y, right_y;
        std::cin >> left_y >> right_y;
        upper.add_line({(left_y - right_y) / m, -left_y});
    }
    for (std::int64_t x = 0; x <= m; ++x) {
        std::cout << -*upper.minimum(x) << (x == m ? '\n' : ' ');
    }
}
