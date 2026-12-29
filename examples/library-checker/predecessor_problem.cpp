// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    std::string present;
    if (!(std::cin >> n >> q >> present)) return 0;
    auto frequencies = [&] {
        std::vector<std::int64_t> initial(n);
        for (std::size_t i = 0; i < n; ++i) initial[i] = present[i] - '0';
        return cp::FenwickTree(initial);
    }();

    for (std::size_t i = 0; i < q; ++i) {
        int type;
        std::size_t key;
        std::cin >> type >> key;
        if (type <= 1) {
            const char next = type == 0 ? '1' : '0';
            if (present[key] != next) {
                frequencies.add(key, next - present[key]);
                present[key] = next;
            }
        } else if (type == 2) {
            std::cout << present[key] << '\n';
        } else {
            // The successor follows all smaller keys. The predecessor ends the inclusive prefix.
            const auto rank = type == 3 ? frequencies.prefix_sum(key) : frequencies.prefix_sum(key + 1) - 1;
            const auto result = frequencies.find_by_order(rank);
            if (result) std::cout << *result << '\n';
            else std::cout << "-1\n";
        }
    }
}
