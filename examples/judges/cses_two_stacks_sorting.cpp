// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "sorting-searching/permutation_sort_witnesses.hpp"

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

    std::size_t n;
    std::cin >> n;
    std::vector<std::size_t> values(n);
    for (auto& value : values) {
        std::cin >> value;
        --value;
    }
    const auto assignment = cp::two_stack_sort_assignment(values);
    if (assignment) print_values(*assignment);
    else std::cout << "IMPOSSIBLE\n";
}
