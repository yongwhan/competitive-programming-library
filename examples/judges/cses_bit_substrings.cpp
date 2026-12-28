// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "numerical-algorithms/subset_and_substring_distributions.hpp"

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

    std::string text;
    std::cin >> text;
    print_values(cp::binary_substring_ones_distribution(text));
}
