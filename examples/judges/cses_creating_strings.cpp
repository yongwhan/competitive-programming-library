// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "strings/string_reordering.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    std::vector<std::string> permutations;
    cp::for_each_distinct_string_permutation(std::move(text), [&](const auto& value) {
        permutations.push_back(value);
    });
    std::cout << permutations.size() << '\n';
    for (const auto& value : permutations) std::cout << value << '\n';
}
