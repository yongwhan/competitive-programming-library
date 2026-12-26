// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/lazy_segment_tree.hpp"

struct Affine {
    std::int64_t multiply;
    std::int64_t add;
};

int main() {
    const std::vector<std::int64_t> values{1, 2, 3, 4};
    const auto combine = [](std::int64_t left, std::int64_t right) { return left + right; };
    const auto map = [](Affine update, std::int64_t sum, std::size_t length) {
        return update.multiply * sum + update.add * static_cast<std::int64_t>(length);
    };
    const auto compose = [](Affine newer, Affine older) {
        return Affine{newer.multiply * older.multiply, newer.multiply * older.add + newer.add};
    };
    cp::LazySegmentTree<std::int64_t, Affine, decltype(combine), decltype(map), decltype(compose)>
        tree(values, 0, combine, map, compose);

    // [1, 2, 3, 4] -> [3, 5, 7, 4] -> [3, 8, 8, 8].
    tree.apply(0, 3, {2, 1});
    tree.apply(1, 4, {0, 8});
    std::cout << "Middle sum " << tree.fold(1, 3) << '\n';
    tree.set(0, 5);
    std::cout << "Total " << tree.all_fold() << '\n';
}
