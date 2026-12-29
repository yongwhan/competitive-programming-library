// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/divisibility_counts.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint64_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::uint64_t> values;
    cp::for_each_floor_quotient_range(n, [&](auto, auto, auto quotient) {
        values.push_back(quotient);
    });
    std::cout << values.size() << '\n';
    while (!values.empty()) {
        std::cout << values.back();
        values.pop_back();
        std::cout << (values.empty() ? '\n' : ' ');
    }
}
