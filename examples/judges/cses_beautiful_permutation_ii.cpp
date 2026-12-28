// SPDX-License-Identifier: MIT
#include <iostream>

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

    int n;
    std::cin >> n;
    const auto permutation = cp::lexicographic_beautiful_permutation(n);
    if (permutation) print_values(*permutation);
    else std::cout << "NO SOLUTION\n";
}
