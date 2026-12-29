// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "data-structures/segment_tree.hpp"

struct BracketSummary {
    int pairs;
    int open;
    int close;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string brackets;
    if (!(std::cin >> brackets)) return 0;
    std::vector<BracketSummary> leaves;
    leaves.reserve(brackets.size());
    for (const char bracket : brackets) {
        leaves.push_back({0, bracket == '(', bracket == ')'});
    }
    const cp::SegmentTree tree(leaves, BracketSummary{}, [](BracketSummary left, BracketSummary right) {
        const int cross = std::min(left.open, right.close);
        return BracketSummary{left.pairs + right.pairs + cross, left.open + right.open - cross,
                              left.close + right.close - cross};
    });

    std::size_t queries;
    std::cin >> queries;
    while (queries--) {
        std::size_t left, right;
        std::cin >> left >> right;
        std::cout << 2 * tree.fold(left - 1, right).pairs << '\n';
    }
}
