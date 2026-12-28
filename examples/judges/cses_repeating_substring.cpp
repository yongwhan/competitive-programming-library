// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>

#include "strings/suffix_array.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    if (!(std::cin >> text)) return 0;
    const auto order = cp::suffix_array(text);
    const auto lcp = cp::longest_common_prefixes(text, order);
    const auto best = std::max_element(lcp.begin(), lcp.end());
    if (best == lcp.end() || *best == 0) {
        std::cout << "-1\n";
    } else {
        const auto rank = static_cast<std::size_t>(best - lcp.begin());
        std::cout << std::string_view(text).substr(order[rank], *best) << '\n';
    }
}
