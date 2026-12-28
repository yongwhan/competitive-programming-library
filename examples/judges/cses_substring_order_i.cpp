// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>

#include "strings/suffix_array.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text;
    std::uint64_t rank;
    if (!(std::cin >> text >> rank)) return 0;
    const auto order = cp::suffix_array(text);
    const auto lcp = cp::longest_common_prefixes(text, order);
    for (std::size_t i = 0; i < order.size(); ++i) {
        const auto shared = i == 0 ? 0 : lcp[i - 1];
        const auto fresh = text.size() - order[i] - shared;
        if (rank <= fresh) {
            std::cout << std::string_view(text).substr(order[i], shared + static_cast<std::size_t>(rank)) << '\n';
            return 0;
        }
        rank -= fresh;
    }
}
