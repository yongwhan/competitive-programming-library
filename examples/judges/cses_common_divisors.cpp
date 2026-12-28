// SPDX-License-Identifier: MIT
#include <algorithm>
#include <iostream>
#include <vector>

#include "mathematics/divisibility_counts.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> frequency(1'000'001);
    int largest = 1;
    for (int i = 0, x; i < n; ++i) {
        std::cin >> x;
        ++frequency[x];
        largest = std::max(largest, x);
    }
    frequency.resize(largest + 1);
    std::cout << cp::greatest_shared_divisor(frequency) << '\n';
}
