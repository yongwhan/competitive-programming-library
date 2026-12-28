// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "trees/tree_reconstruction.hpp"

namespace {

template<class Range>
void print_edges(const Range& edges) {
    for (const auto& [a, b] : edges) std::cout << a + 1 << ' ' << b + 1 << '\n';
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    std::cin >> n;
    std::vector<std::size_t> code(n - 2);
    for (auto& v : code) { std::cin >> v; --v; }
    print_edges(cp::decode_prufer(code));
}
