// SPDX-License-Identifier: MIT
#include <iostream>

#include "interactive/protocol_algorithms.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    if (!(std::cin >> n >> k)) return 0;
    cp::InteractiveChannel judge(std::cin, std::cout);
    const auto result = cp::kth_highest_two_score_lists(n, k, [&](char country, int rank) {
        return judge.ask<int>(country, rank);
    });
    judge.send('!', result);
}
