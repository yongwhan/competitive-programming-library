// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "interactive/protocol_algorithms.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    cp::InteractiveChannel judge(std::cin, std::cout);
    cp::sort_with_inversion_feedback(n, [&](int left, int right) {
        return judge.ask<std::int64_t>(left, right);
    });
}
