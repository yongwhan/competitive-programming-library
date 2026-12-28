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
    const auto lcp = cp::longest_common_prefixes(text, order);
    std::vector<int> difference(text.size() + 2);
    for (std::size_t i = 0; i < order.size(); ++i) {
        const auto shared = i == 0 ? 0 : lcp[i - 1];
        ++difference[shared + 1];
        --difference[text.size() - order[i] + 1];
    }
    int count = 0;
    for (std::size_t length = 1; length <= text.size(); ++length) {
        count += difference[length];
        std::cout << count << (length == text.size() ? '\n' : ' ');
    }
}
