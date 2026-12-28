// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "interactive/protocol_algorithms.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    cp::InteractiveChannel judge(std::cin, std::cout);
    const auto answer = cp::find_ranked_permutation(n, [&](int i, int j) {
        return judge.ask<std::string>('?', i, j) == "YES";
    });
    judge.report_permutation(answer);
}
