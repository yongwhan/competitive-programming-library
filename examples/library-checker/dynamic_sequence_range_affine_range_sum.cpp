// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/implicit_treap.hpp"
#include "data-structures/lazy_action.hpp"

struct Affine {
    std::uint64_t multiplier, offset;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t length, queries;
    if (!(std::cin >> length >> queries)) {
        return 0;
    }
    std::vector<std::uint64_t> values(length);
    for (auto& value : values) {
        std::cin >> value;
    }

    constexpr std::uint64_t modulus = 998244353;
    const auto sum = [](auto a, auto b) { return (a + b) % modulus; };
    const auto map = [](const Affine& action, std::uint64_t value, std::size_t count) {
        return (action.multiplier * value + action.offset * count) % modulus;
    };
    const auto compose = [](const Affine& newer, const Affine& older) {
        return Affine{newer.multiplier * older.multiplier % modulus,
                      (newer.multiplier * older.offset + newer.offset) % modulus};
    };
    cp::ImplicitTreap sequence(values, std::uint64_t{0}, sum, cp::make_lazy_action<Affine>(map, compose));
    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t begin;
        std::cin >> type >> begin;
        if (type == 0) {
            std::uint64_t value;
            std::cin >> value;
            sequence.insert(begin, value);
        } else if (type == 1) {
            sequence.erase(begin);
        } else {
            std::size_t end;
            std::cin >> end;
            if (type == 2) {
                sequence.reverse(begin, end);
            } else if (type == 3) {
                Affine action{};
                std::cin >> action.multiplier >> action.offset;
                sequence.apply(begin, end, action);
            } else {
                std::cout << sequence.fold(begin, end) << '\n';
            }
        }
    }
}
