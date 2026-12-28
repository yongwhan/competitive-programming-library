// SPDX-License-Identifier: MIT
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

#include "data-structures/segment_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> heights(n);
    for (auto& height : heights) std::cin >> height;

    std::vector<int> left(n), right(n), stack;
    for (int i = 0; i < n; ++i) {
        while (!stack.empty() && heights[stack.back()] < heights[i]) stack.pop_back();
        left[i] = stack.empty() ? 0 : stack.back() + 1;
        stack.push_back(i);
    }
    stack.clear();
    for (int i = n - 1; i >= 0; --i) {
        while (!stack.empty() && heights[stack.back()] < heights[i]) stack.pop_back();
        right[i] = stack.empty() ? n : stack.back();
        stack.push_back(i);
    }

    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) { return heights[a] < heights[b]; });
    const auto maximum = [](int a, int b) { return std::max(a, b); };
    cp::SegmentTree<int, decltype(maximum)> best(std::vector<int>(n), 0, maximum);
    // All valid destinations are strictly lower and between the blocking peaks.
    for (int i : order) best.set(i, 1 + best.fold(left[i], right[i]));
    std::cout << best.all_fold() << '\n';
}
