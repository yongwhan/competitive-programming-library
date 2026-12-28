// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "dynamic-programming/grid_histogram_distribution.hpp"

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

    std::size_t n, m;
    std::cin >> n >> m;
    std::vector<std::string> grid(n);
    for (auto& row : grid) std::cin >> row;
    for (const auto& row : cp::clear_rectangle_size_distribution(grid, '.')) print_values(row);
}
