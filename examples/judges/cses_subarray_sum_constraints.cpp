// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "graphs/prefix_sum_constraints.hpp"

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

    std::size_t n, m;
    std::cin >> n >> m;
    std::vector<cp::SubarraySumConstraint> constraints(m);
    for (auto& [begin, end, sum] : constraints) {
        std::cin >> begin >> end >> sum;
        --begin;
    }
    const auto answer = cp::realize_subarray_sums(n, constraints);
    if (!answer) {
        std::cout << "NO\n";
        return 0;
    }
    std::cout << "YES\n";
    print_values(*answer);
}
