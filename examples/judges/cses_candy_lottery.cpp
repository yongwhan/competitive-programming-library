// SPDX-License-Identifier: MIT
#include <iostream>
#include "mathematics/exact_decimal_ratio.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    if (!(std::cin >> n >> k)) return 0;
    using Count = cp::DecimalCount<24>;
    Count total(1);
    for (int i = 0; i < n; ++i) total *= k;
    // The tail sum E[max] = sum_{v=0}^{k-1} P(max > v).
    Count numerator = total;
    numerator *= k;
    for (int v = 1; v < k; ++v) {
        Count power(1);
        for (int i = 0; i < n; ++i) power *= v;
        numerator -= power;
    }
    std::cout << cp::ratio_decimal_six(numerator, total, k) << '\n';
}
