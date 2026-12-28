// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <vector>

#include "data-structures/persistent_lazy_segment_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;

    const auto assign = [](int value, std::int64_t, std::size_t length) {
        return value * static_cast<std::int64_t>(length);
    };
    const auto latest = [](int newer, int) { return newer; };
    cp::PersistentLazySegmentTree<std::int64_t, int, std::plus<>, decltype(assign), decltype(latest)>
        sums(values, 0, std::plus<>{}, assign, latest);
    std::vector<std::size_t> roots{sums.initial_root()};
    roots.reserve(q + 1);

    while (q--) {
        int kind;
        std::size_t k;
        std::cin >> kind >> k;
        --k;
        if (kind == 1) {
            std::size_t a;
            int value;
            std::cin >> a >> value;
            roots[k] = sums.apply(roots[k], a - 1, a, value);
        } else if (kind == 2) {
            std::size_t a, b;
            std::cin >> a >> b;
            std::cout << sums.fold(roots[k], a - 1, b) << '\n';
        } else {
            roots.push_back(roots[k]);
        }
    }
}
