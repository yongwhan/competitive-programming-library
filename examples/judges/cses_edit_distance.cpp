// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>

#include "dynamic-programming/edit_distance.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string a, b;
    if (!(std::cin >> a >> b)) {
        return 0;
    }
    std::cout << cp::edit_distance(a, b) << '\n';
}
