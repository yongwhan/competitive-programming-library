// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>
#include "mathematics/exact_decimal_ratio.hpp"
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, a, b;
    if (!(std::cin >> n >> a >> b)) return 0;
    using Count = cp::DecimalCount<10>;
    std::vector<Count> counts(6 * n + 1);
    counts[0] = Count(1);
    Count total(1);
    for (int roll = 1; roll <= n; ++roll) {
        for (int sum = 6 * roll; sum >= 0; --sum) {
            Count next;
            for (int face = 1; face <= 6 && face <= sum; ++face) next += counts[sum - face];
            counts[sum] = next;
        }
        total *= 6;
    }
    Count favorable;
    for (int sum = a; sum <= b; ++sum) favorable += counts[sum];
    std::cout << cp::ratio_decimal_six(favorable, total, 1) << '\n';
}
