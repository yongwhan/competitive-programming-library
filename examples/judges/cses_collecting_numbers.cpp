// SPDX-License-Identifier: MIT
#include <iostream>
#include <utility>
#include <vector>

#include "sorting-searching/ordered_updates.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> values(n);
    for (auto& value : values) std::cin >> value;
    cp::CollectingRounds tracker(std::move(values));
    std::cout << tracker.rounds() << '\n';
}
