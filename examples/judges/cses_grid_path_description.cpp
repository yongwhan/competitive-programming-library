// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "introductory/exhaustive_search.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string description;
    if (!(std::cin >> description)) return 0;
    std::cout << cp::count_grid_path_descriptions(description) << '\n';
}
