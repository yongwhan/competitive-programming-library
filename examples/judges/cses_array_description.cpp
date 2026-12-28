// SPDX-License-Identifier: MIT
#include <iostream>
#include <vector>

#include "dynamic-programming/counting_recurrences.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, alphabet;
    if (!(std::cin >> n >> alphabet)) return 0;
    std::vector<int> description(n);
    for (auto& value : description) std::cin >> value;
    std::cout << cp::adjacent_difference_one_count<1'000'000'007>(description, alphabet) << '\n';
}
