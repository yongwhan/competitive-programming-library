// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "trees/link_cut_tree.hpp"

struct AffineFunction {
    std::uint64_t multiply;
    std::uint64_t add;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, queries;
    if (!(std::cin >> vertices >> queries)) {
        return 0;
    }
    std::vector<AffineFunction> values(vertices);
    for (auto& value : values) {
        std::cin >> value.multiply >> value.add;
    }
    constexpr std::uint64_t modulus = 998244353;
    const auto combine = [](AffineFunction first, AffineFunction next) {
        return AffineFunction{next.multiply * first.multiply % modulus,
                              (next.multiply * first.add + next.add) % modulus};
    };
    cp::LinkCutTree forest(values, AffineFunction{1, 0}, combine);
    for (std::size_t i = 1; i < vertices; ++i) {
        std::size_t u, v;
        std::cin >> u >> v;
        forest.link(u, v);
    }
    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::cin >> type;
        if (type == 0) {
            std::size_t u, v, w, x;
            std::cin >> u >> v >> w >> x;
            forest.cut(u, v);
            forest.link(w, x);
        } else if (type == 1) {
            std::size_t vertex;
            AffineFunction value{};
            std::cin >> vertex >> value.multiply >> value.add;
            forest.set(vertex, value);
        } else {
            std::size_t u, v;
            std::uint64_t input;
            std::cin >> u >> v >> input;
            const auto function = forest.path_fold(u, v).value();
            std::cout << (function.multiply * input + function.add) % modulus << '\n';
        }
    }
}
