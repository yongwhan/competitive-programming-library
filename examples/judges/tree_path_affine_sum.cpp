// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/lazy_action.hpp"
#include "trees/link_cut_tree.hpp"

struct Affine {
    std::uint64_t multiplier, offset;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t vertices, queries;
    if (!(std::cin >> vertices >> queries)) {
        return 0;
    }

    constexpr std::uint64_t modulus = 51061;
    const auto sum = [](auto a, auto b) { return (a + b) % modulus; };
    const auto map = [](const Affine& action, std::uint64_t value, std::size_t count) {
        return (action.multiplier * value + action.offset * count) % modulus;
    };
    const auto compose = [](const Affine& newer, const Affine& older) {
        return Affine{newer.multiplier * older.multiplier % modulus,
                      (newer.multiplier * older.offset + newer.offset) % modulus};
    };
    cp::LinkCutTree forest(std::vector<std::uint64_t>(vertices, 1), std::uint64_t{0}, sum,
                           cp::make_lazy_action<Affine>(map, compose));
    for (std::size_t i = 1; i < vertices; ++i) {
        std::size_t u, v;
        std::cin >> u >> v;
        forest.link(u - 1, v - 1);
    }
    for (std::size_t i = 0; i < queries; ++i) {
        char type;
        std::size_t u, v;
        std::cin >> type >> u >> v;
        --u;
        --v;
        if (type == '-') {
            std::size_t a, b;
            std::cin >> a >> b;
            forest.cut(u, v);
            forest.link(a - 1, b - 1);
        } else if (type == '/') {
            std::cout << forest.path_fold(u, v).value() << '\n';
        } else {
            std::uint64_t amount;
            std::cin >> amount;
            const auto action = type == '+' ? Affine{1, amount} : Affine{amount, 0};
            forest.apply_path(u, v, action);
        }
    }
}
