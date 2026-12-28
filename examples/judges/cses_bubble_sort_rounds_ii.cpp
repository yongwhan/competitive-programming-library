// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "sorting-searching/permutation_tools.hpp"

namespace {

template<class Range>
void print_values(const Range& values) {
    bool first = true;
    for (const auto value : values) {
        if (!first) std::cout << ' ';
        std::cout << value;
        first = false;
    }
    std::cout << '\n';
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, rounds;
    std::cin >> n >> rounds;
    std::vector<int> values(n);
    for (auto& value : values) std::cin >> value;
    print_values(cp::after_bubble_sort_rounds(values, rounds));
}
