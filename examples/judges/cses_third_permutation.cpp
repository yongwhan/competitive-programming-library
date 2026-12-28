// SPDX-License-Identifier: MIT
#include <iostream>
#include <cstddef>
#include <vector>

#include "sorting-searching/permutation_constructions.hpp"

namespace {

void print_row(const std::vector<int>& values) {
    for (std::size_t i = 0; i < values.size(); ++i) {
        std::cout << (i == 0 ? "" : " ") << values[i];
    }
    std::cout << '\n';
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> first(n), second(n);
    for (auto& value : first) std::cin >> value;
    for (auto& value : second) std::cin >> value;
    if (const auto answer = cp::permutation_avoiding_two(first, second)) {
        print_row(*answer);
    } else {
        std::cout << "IMPOSSIBLE\n";
    }
}
