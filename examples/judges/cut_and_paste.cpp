// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "data-structures/implicit_treap.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t length, operations;
    std::string text;
    if (!(std::cin >> length >> operations >> text)) {
        return 0;
    }
    const auto first = [](char a, char b) { return a == '\0' ? b : a; };
    cp::ImplicitTreap sequence(std::vector<char>(text.begin(), text.end()), '\0', first);
    for (std::size_t i = 0; i < operations; ++i) {
        std::size_t begin, end;
        std::cin >> begin >> end;
        --begin;
        auto middle = sequence.split(begin);
        auto tail = middle.split(end - begin);
        sequence.merge(std::move(tail));
        sequence.merge(std::move(middle));
    }

    const auto values = sequence.to_vector();
    std::cout.write(values.data(), static_cast<std::streamsize>(length));
    std::cout << '\n';
}
