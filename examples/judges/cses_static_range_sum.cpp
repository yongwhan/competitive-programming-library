// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <vector>

#include "data-structures/prefix_fold.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;

    const cp::PrefixFold sums(values, std::int64_t{0}, std::plus<>{},
                              [](auto prefix, auto whole) { return whole - prefix; });
    while (q--) {
        std::size_t a, b;
        std::cin >> a >> b;
        std::cout << sums.fold(a - 1, b) << '\n';
    }
}
