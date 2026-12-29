// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/prime_sieve.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::uint32_t n, stride, offset;
    if (!(std::cin >> n >> stride >> offset)) return 0;
    std::uint32_t root = 0;
    while (std::uint64_t{root + 1} * (root + 1) <= n) ++root;
    const cp::PrimeSieve base(root);

    std::vector<std::uint32_t> selected;
    std::uint32_t total = 0, next = offset;
    const auto visit_prime = [&](std::uint32_t prime) {
        if (total == next) {
            selected.push_back(prime);
            next += stride;
        }
        ++total;
    };
    if (n >= 2) visit_prime(2);

    constexpr std::uint32_t block = 1U << 16;
    std::vector<unsigned char> marked(block);
    for (std::uint32_t low = 3; low <= n; low += 2 * block) {
        const auto slots = std::min(block, (n - low) / 2 + 1);
        const auto high = low + 2 * (slots - 1);
        std::fill_n(marked.begin(), slots, 0);
        for (const auto prime : base.primes()) {
            if (prime == 2) continue;
            if (prime * prime > high) break;
            auto first = std::max(prime * prime, (low + prime - 1) / prime * prime);
            if (first % 2 == 0) first += prime;
            for (auto i = (first - low) / 2; i < slots; i += prime) marked[i] = 1;
        }
        for (std::uint32_t i = 0; i < slots; ++i) {
            if (!marked[i]) visit_prime(low + 2 * i);
        }
    }

    std::cout << total << ' ' << selected.size() << '\n';
    for (std::size_t i = 0; i < selected.size(); ++i) {
        if (i != 0) std::cout << ' ';
        std::cout << selected[i];
    }
    if (!selected.empty()) std::cout << '\n';
}
