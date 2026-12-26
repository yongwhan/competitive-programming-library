// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <vector>

#include "data-structures/implicit_treap.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t length, queries;
    if (!(std::cin >> length >> queries)) {
        return 0;
    }
    std::vector<std::int64_t> values(length);
    for (auto& value : values) {
        std::cin >> value;
    }
    cp::ImplicitTreap sequence(values, std::int64_t{0}, std::plus<>{});
    for (std::size_t i = 0; i < queries; ++i) {
        int type;
        std::size_t begin, end;
        std::cin >> type >> begin >> end;
        if (type == 0) {
            sequence.reverse(begin, end);
        } else {
            std::cout << sequence.fold(begin, end) << '\n';
        }
    }
}
