// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "strings/inverse_burrows_wheeler.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string transformed;
    if (!(std::cin >> transformed)) return 0;
    std::cout << *cp::inverse_burrows_wheeler(transformed, '#') << '\n';
}
