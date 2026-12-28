// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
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

    std::size_t n, m, k;
    std::cin >> n >> m >> k;
    std::vector<std::int64_t> values(n);
    for (auto& value : values) std::cin >> value;
    print_values(cp::smallest_fixed_subset_sums(std::move(values), m, k));
}
