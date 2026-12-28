// SPDX-License-Identifier: MIT
#include <iostream>
#include <numeric>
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
    std::vector<int> first(n);
    std::iota(first.begin(), first.end(), 1);
    print_row(first);
    print_row(cp::prime_sum_permutation(n));
}
