// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <vector>

#include "data-structures/implicit_treap.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    cp::ImplicitTreap sequence(values, std::int64_t{0}, std::plus<std::int64_t>{});
    while (m--) {
        int type;
        std::size_t left, right;
        std::cin >> type >> left >> right;
        if (type == 1) sequence.reverse(left - 1, right);
        else std::cout << sequence.fold(left - 1, right) << '\n';
    }
}
