// SPDX-License-Identifier: MIT
#include <cstdint>
#include <iostream>

#include "sorting-searching/ordered_updates.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::int64_t length;
    int n;
    if (!(std::cin >> length >> n)) return 0;
    cp::LargestGapAfterInsert gaps(length);
    for (int i = 0; i < n; ++i) {
        std::int64_t position;
        std::cin >> position;
        std::cout << gaps.insert(position) << (i + 1 == n ? '\n' : ' ');
    }
}
