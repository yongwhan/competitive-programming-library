// SPDX-License-Identifier: MIT
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/disjoint_set.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<std::uint64_t> sums(n);
    for (auto& value : sums) std::cin >> value;

    std::vector<cp::DisjointSet> levels;
    for (std::size_t length = 1; length <= n; length *= 2) levels.emplace_back(n - length + 1);
    constexpr std::uint64_t mod = 998244353;
    std::uint64_t result = 0;
    const auto join = [&](const auto& self, std::size_t level, std::size_t a, std::size_t b) -> void {
        auto& sets = levels[level];
        if (level != 0) {
            // A previously joined block already implies all its coordinate-wise joins.
            if (!sets.unite(a, b)) return;
            const auto half = std::size_t{1} << (level - 1);
            self(self, level - 1, a, b);
            self(self, level - 1, a + half, b + half);
            return;
        }
        const auto first = sets.find(a), second = sets.find(b);
        if (!sets.unite(first, second)) return;
        result = (result + sums[first] * sums[second]) % mod;
        sums[sets.find(first)] = (sums[first] + sums[second]) % mod;
    };

    while (q-- != 0) {
        std::size_t length, a, b;
        std::cin >> length >> a >> b;
        for (std::size_t level = 0; length != 0; ++level, length /= 2) {
            if (length % 2 == 0) continue;
            join(join, level, a, b);
            a += std::size_t{1} << level;
            b += std::size_t{1} << level;
        }
        std::cout << result << '\n';
    }
}
