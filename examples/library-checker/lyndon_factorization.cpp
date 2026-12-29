// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "strings/suffix_array.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    const auto order = cp::suffix_array(text);
    const auto n = text.size();
    std::vector<std::size_t> rank(n), next(n, n), stack;
    for (std::size_t i = 0; i < n; ++i) rank[order[i]] = i;
    for (std::size_t i = n; i-- > 0;) {
        while (!stack.empty() && rank[stack.back()] > rank[i]) stack.pop_back();
        if (!stack.empty()) next[i] = stack.back();
        stack.push_back(i);
    }

    // The first smaller suffix ends the longest Lyndon word starting at this offset.
    std::cout << 0;
    for (std::size_t i = 0; i < n;) {
        i = next[i];
        std::cout << ' ' << i;
    }
    std::cout << '\n';
}
