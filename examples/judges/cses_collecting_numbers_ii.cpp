// SPDX-License-Identifier: MIT
#include <iostream>
#include <utility>
#include <vector>

#include "sorting-searching/ordered_updates.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    int queries;
    if (!(std::cin >> n >> queries)) return 0;
    std::vector<int> values(n);
    for (auto& value : values) std::cin >> value;
    cp::CollectingRounds tracker(std::move(values));
    while (queries--) {
        int a, b;
        std::cin >> a >> b;
        std::cout << tracker.swap_positions(a - 1, b - 1) << '\n';
    }
}
