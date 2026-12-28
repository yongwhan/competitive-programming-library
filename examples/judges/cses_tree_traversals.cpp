// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "trees/tree_reconstruction.hpp"

namespace {

template<class Range>
void print_list(const Range& values, int offset = 0) {
    bool first = true;
    for (const auto value : values) {
        if (!first) std::cout << ' ';
        std::cout << (value + offset);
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
    std::vector<std::size_t> preorder(n), inorder(n);
    for (auto& v : preorder) { std::cin >> v; --v; }
    for (auto& v : inorder) { std::cin >> v; --v; }
    print_list(cp::binary_tree_postorder(preorder, inorder), 1);
}
