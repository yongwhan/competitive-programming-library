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

    int cases;
    std::cin >> cases;
    while (cases-- > 0) {
        int n, length;
        std::cin >> n >> length;
        if (const auto answer = cp::permutation_with_monotone_length(n, length)) {
            print_row(*answer);
        } else {
            std::cout << "IMPOSSIBLE\n";
        }
    }
}
