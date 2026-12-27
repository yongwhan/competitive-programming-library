// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/li_chao_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    std::int64_t initial;
    if (!(std::cin >> n >> initial)) {
        return 0;
    }
    std::vector<std::int64_t> strengths(n), skills(n);
    for (auto& strength : strengths) {
        std::cin >> strength;
    }
    for (auto& skill : skills) {
        std::cin >> skill;
    }
    cp::LiChaoTree tree(strengths);
    tree.add_line({initial, 0});
    std::int64_t time = 0;
    for (std::size_t i = 0; i < n; ++i) {
        time = *tree.minimum(strengths[i]);
        tree.add_line({skills[i], time});
    }
    std::cout << time << '\n';
}
