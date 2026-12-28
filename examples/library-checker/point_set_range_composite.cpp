// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/point_range_fold.hpp"
#include "data-structures/segment_tree.hpp"

struct AffineFunction {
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
    std::vector<AffineFunction> functions(count);
    for (auto& function : functions) {
        std::cin >> function.multiply >> function.add;
    }
    constexpr std::uint64_t modulus = 998244353;
    const auto combine = [](AffineFunction first, AffineFunction next) {
        return AffineFunction{next.multiply * first.multiply % modulus,
                              (next.multiply * first.add + next.add) % modulus};
    };
    cp::SegmentTree tree(functions, AffineFunction{1, 0}, combine);

    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t begin;
        std::cin >> type >> begin;
        if (type == 0) {
            AffineFunction function{};
            std::cin >> function.multiply >> function.add;
            tree.set(begin, function);
        } else {
            std::size_t end;
            std::uint64_t value;
            std::cin >> end >> value;
            const auto function = tree.fold(begin, end);
            std::cout << (function.multiply * value + function.add) % modulus << '\n';
        }
    }
}
