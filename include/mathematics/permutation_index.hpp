// SPDX-License-Identifier: MIT
#ifndef CP_PERMUTATION_INDEX_HPP
#define CP_PERMUTATION_INDEX_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <vector>

namespace cp {

namespace permutation_index_detail {

constexpr auto factorials() {
    std::array<std::uint64_t, 21> result{1};
    for (std::size_t i = 1; i < result.size(); ++i) result[i] = i * result[i - 1];
    return result;
}
inline constexpr auto factorial = factorials();

}  // namespace permutation_index_detail

// Lexicographic rank of a permutation of 1..n for n <= 20. Ranks start at 1.
inline std::uint64_t permutation_rank(const std::vector<int>& permutation) {
    assert(permutation.size() <= 20);
    std::vector<int> available(permutation.size());
    std::iota(available.begin(), available.end(), 1);
    std::uint64_t rank = 1;
    for (int value : permutation) {
        const auto position = std::find(available.begin(), available.end(), value);
        assert(position != available.end());
        rank += (position - available.begin()) * permutation_index_detail::factorial[available.size() - 1];
        available.erase(position);
    }
    return rank;
}

inline std::vector<int> permutation_from_rank(int n, std::uint64_t rank) {
    const auto& factorial = permutation_index_detail::factorial;
    assert(0 <= n && n <= 20 && rank > 0 && rank <= factorial[n]);
    std::vector<int> available(n), result;
    std::iota(available.begin(), available.end(), 1);
    result.reserve(n);
    --rank;
    for (int i = n - 1; i >= 0; --i) {
        const auto position = available.begin() + rank / factorial[i];
        rank %= factorial[i];
        result.push_back(*position);
        available.erase(position);
    }
    return result;
}

// One-based label of the kth removal when every second person is removed.
inline int josephus_step_two(int n, int k) {
    assert(1 <= k && k <= n);
    const int evens = n / 2;
    const int first_pass = evens + n % 2;
    if (k <= first_pass) return k <= evens ? 2 * k : 1;
    const int survivor = josephus_step_two(evens, k - first_pass);
    return n % 2 ? 2 * survivor + 1 : 2 * survivor - 1;
}


// Emit counts of permutations with no fixed points for sizes 0 through n.
template<class Emit>
void for_each_derangement_count_mod(int n, std::int64_t mod, Emit emit) {
    assert(n >= 0 && 0 < mod && mod <= 1'000'000'007);
    std::int64_t previous = 1 % mod, current = 0;
    emit(0, previous);
    if (n == 0) return;
    emit(1, current);
    for (std::int64_t i = 2; i <= n; ++i) {
        const auto next = (i - 1) * (current + previous) % mod;
        previous = current;
        current = next;
        emit(static_cast<int>(i), current);
    }
}

// Count permutations of n elements with no fixed points, modulo mod.
inline std::int64_t derangement_count_mod(int n, std::int64_t mod) {
    std::int64_t result = 0;
    for_each_derangement_count_mod(n, mod, [&](int, std::int64_t value) { result = value; });
    return result;
}

}  // namespace cp
#endif
