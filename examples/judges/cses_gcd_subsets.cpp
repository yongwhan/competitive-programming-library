// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "numerical-algorithms/subset_and_substring_distributions.hpp"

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
    std::vector<unsigned> values(n);
    for (auto& value : values) std::cin >> value;
    auto counts = cp::subset_gcd_distribution<1'000'000'007>(values);
    counts.resize(n + 1);
    counts.erase(counts.begin());
    print_values(counts);
}
