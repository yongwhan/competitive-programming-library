// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "sorting-searching/subset_sum_enumeration.hpp"

namespace {

template<class Range>
void print_values(const Range& values) {
    bool first = true;
    for (const auto value : values) {
        if (!first) std::cout << ' ';
        std::cout << value;
        first = false;
    }
    std::cout << '\n';
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::cin >> n;
    std::vector<std::uint64_t> values(n);
    for (auto& value : values) std::cin >> value;
    const auto [left, right] = cp::equal_sum_disjoint_subset_masks(values);
    if (!left || !right) {
        std::cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (auto mask : {left, right}) {
        std::vector<std::uint64_t> subset;
        for (std::size_t i = 0; i < n; ++i) if (mask >> i & 1) subset.push_back(values[i]);
        std::cout << subset.size() << '\n';
        print_values(subset);
    }
}
