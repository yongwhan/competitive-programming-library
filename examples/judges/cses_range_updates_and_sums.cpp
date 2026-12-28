// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <vector>

#include "data-structures/lazy_segment_tree.hpp"

struct Update {
    std::int64_t scale, offset;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    const auto map = [](Update update, std::int64_t sum, std::size_t length) {
        return update.scale * sum + update.offset * static_cast<std::int64_t>(length);
    };
    const auto compose = [](Update newer, Update older) {
        return Update{newer.scale * older.scale, newer.scale * older.offset + newer.offset};
    };
    cp::LazySegmentTree<std::int64_t, Update, std::plus<>, decltype(map), decltype(compose)>
        sums(values, 0, std::plus<>{}, map, compose);

    while (q--) {
        int kind;
        std::size_t a, b;
        std::cin >> kind >> a >> b;
        if (kind == 3) {
            std::cout << sums.fold(a - 1, b) << '\n';
        } else {
            std::int64_t value;
            std::cin >> value;
            sums.apply(a - 1, b, {kind == 1 ? 1 : 0, value});
        }
    }
}
