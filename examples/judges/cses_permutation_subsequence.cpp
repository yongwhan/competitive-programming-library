// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "sorting-searching/permutation_tools.hpp"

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
    std::vector<std::size_t> first(n), second(m);
    for (auto& value : first) { std::cin >> value; --value; }
    for (auto& value : second) { std::cin >> value; --value; }
    auto answer = cp::permutation_common_subsequence(first, second);
    std::cout << answer.size() << '\n';
    for (auto& value : answer) ++value;
    print_values(answer);
}
