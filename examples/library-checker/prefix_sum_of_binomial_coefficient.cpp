// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "data-structures/mo_algorithm.hpp"
#include "mathematics/prime_binomial.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t q;
    if (!(std::cin >> q)) return 0;
    std::vector<cp::MoQuery> queries(q);
    std::size_t limit = 0;
    for (auto& [k, n] : queries) {
        std::cin >> n >> k;
        limit = std::max(limit, n);
    }

    constexpr std::uint64_t mod = 998244353;
    const cp::PrimeBinomial factorials(mod, limit);
    const auto choose = [&](std::size_t n, std::size_t k) -> std::uint64_t {
        if (k > n) return 0;
        return std::uint64_t{factorials.factorial(n)} * factorials.inverse_factorial(k) % mod *
            factorials.inverse_factorial(n - k) % mod;
    };

    // Treat (k, n) as the Mo endpoints and maintain the binomial prefix at that pair.
    std::size_t n = 0, k = 0;
    std::uint64_t sum = 1;
    const auto smaller_k = [&](std::size_t) {
        sum = (sum + mod - choose(n, k)) % mod;
        --k;
    };
    const auto larger_k = [&](std::size_t) { sum = (sum + choose(n, ++k)) % mod; };
    const auto larger_n = [&](std::size_t) {
        sum = (2 * sum + mod - choose(n, k)) % mod;
        ++n;
    };
    const auto smaller_n = [&](std::size_t) {
        sum = (sum + choose(--n, k)) % mod * ((mod + 1) / 2) % mod;
    };
    std::vector<std::uint64_t> answers(q);
    cp::mo_algorithm(limit, queries, smaller_k, larger_n, larger_k, smaller_n,
                     [&](std::size_t id) { answers[id] = sum; });
    for (const auto value : answers) std::cout << value << '\n';
}
