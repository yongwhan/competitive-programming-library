// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/lazy_segment_tree.hpp"

struct AffineUpdate {
    std::uint64_t multiply;
    std::uint64_t add;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t count, queries;
    if (!(std::cin >> count >> queries)) {
        return 0;
    }
    std::vector<std::uint64_t> values(count);
    for (auto& value : values) {
        std::cin >> value;
    }
    constexpr std::uint64_t modulus = 998244353;
    const auto combine = [](std::uint64_t left, std::uint64_t right) { return (left + right) % modulus; };
    const auto map = [](AffineUpdate update, std::uint64_t sum, std::size_t length) {
        return (update.multiply * sum + update.add * (length % modulus)) % modulus;
    };
    const auto compose = [](AffineUpdate newer, AffineUpdate older) {
        return AffineUpdate{newer.multiply * older.multiply % modulus,
                            (newer.multiply * older.add + newer.add) % modulus};
    };
    cp::LazySegmentTree<std::uint64_t, AffineUpdate, decltype(combine), decltype(map), decltype(compose)>
        tree(values, 0, combine, map, compose);

    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t begin;
        std::cin >> type >> begin;
        if (type == 0) {
            AffineUpdate update{};
            std::size_t end;
            std::cin >> end >> update.multiply >> update.add;
            tree.apply(begin, end, update);
        } else {
            std::cout << tree.fold(begin, begin + 1) << '\n';
        }
    }
}
