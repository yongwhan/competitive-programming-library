// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "data-structures/implicit_treap.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, m;
    std::string text;
    if (!(std::cin >> n >> m >> text)) return 0;
    const auto first = [](char a, char b) { return a == '\0' ? b : a; };
    cp::ImplicitTreap sequence(std::vector<char>(text.begin(), text.end()), '\0', first);
    for (std::size_t i = 0; i < m; ++i) {
        std::size_t left, right;
        std::cin >> left >> right;
        sequence.reverse(left - 1, right);
    }
    const auto result = sequence.to_vector();
    std::cout.write(result.data(), static_cast<std::streamsize>(result.size()));
    std::cout << '\n';
}
