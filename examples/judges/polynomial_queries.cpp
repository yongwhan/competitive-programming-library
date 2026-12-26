// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <vector>

#include "data-structures/implicit_treap.hpp"
#include "data-structures/lazy_action.hpp"

struct Progression {
    std::int64_t first, step;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) {
        return 0;
    }
    std::vector<std::int64_t> values(n);
    for (auto& value : values) {
        std::cin >> value;
    }
    const auto update = cp::make_position_dependent_lazy_action<Progression>(
        [](Progression tag, std::int64_t sum, std::size_t length) {
            const auto n = static_cast<std::int64_t>(length);
            return sum + n * tag.first + n * (n - 1) / 2 * tag.step;
        },
        [](Progression newer, Progression older) {
            return Progression{newer.first + older.first, newer.step + older.step};
        },
        [](Progression tag, std::size_t offset) {
            return Progression{tag.first + static_cast<std::int64_t>(offset) * tag.step, tag.step};
        },
        [](Progression tag, std::size_t length) {
            return Progression{tag.first + (static_cast<std::int64_t>(length) - 1) * tag.step, -tag.step};
        });
    cp::ImplicitTreap sequence(values, std::int64_t{0}, std::plus<>{}, update);
    for (std::size_t i = 0; i < q; ++i) {
        int type;
        std::size_t left, right;
        std::cin >> type >> left >> right;
        if (type == 1) {
            sequence.apply(left - 1, right, {1, 1});
        } else {
            std::cout << sequence.fold(left - 1, right) << '\n';
        }
    }
}
