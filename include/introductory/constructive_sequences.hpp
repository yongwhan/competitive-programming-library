// SPDX-License-Identifier: MIT
#ifndef CP_INTRODUCTORY_CONSTRUCTIVE_SEQUENCES_HPP
#define CP_INTRODUCTORY_CONSTRUCTIVE_SEQUENCES_HPP

#include <cstdint>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

// Permute 1..n so every pair of adjacent values differs by at least two.
inline std::optional<std::vector<int>> nonconsecutive_permutation(int n) {
    if (n == 2 || n == 3) return std::nullopt;
    std::vector<int> result;
    result.reserve(n);
    for (std::int64_t i = 2; i <= n; i += 2) result.push_back(static_cast<int>(i));
    for (std::int64_t i = 1; i <= n; i += 2) result.push_back(static_cast<int>(i));
    return result;
}

using IntegerPartition = std::pair<std::vector<int>, std::vector<int>>;

inline std::optional<IntegerPartition> equal_sum_partition(int n) {
    const auto total = std::int64_t{n} * (std::int64_t{n} + 1) / 2;
    if (total % 2 != 0) return std::nullopt;
    auto missing = total / 2;
    IntegerPartition result;
    for (int value = n; value > 0; --value) {
        if (value <= missing) {
            missing -= value;
            result.first.push_back(value);
        } else {
            result.second.push_back(value);
        }
    }
    return result;
}

// Each player plays 1..n in some order. A higher card wins that round.
inline std::optional<IntegerPartition> raab_card_orders(int n, int first_score, int second_score) {
    if ((first_score == 0) != (second_score == 0) || first_score > n - second_score) {
        return std::nullopt;
    }
    IntegerPartition result{std::vector<int>(n), std::vector<int>(n)};
    std::iota(result.first.begin(), result.first.end(), 1);
    std::iota(result.second.begin(), result.second.end(), 1);
    const int active = first_score + second_score;
    for (int i = 0; i < active; ++i) {
        const int rotated = i < second_score ? i + first_score : i - second_score;
        result.second[i] = rotated + 1;
    }
    return result;
}

inline constexpr std::uint64_t reflected_gray_code(std::uint64_t index) {
    return index ^ (index >> 1);
}

namespace hanoi_detail {

template<class Visit>
void move(int disks, int from, int to, int spare, Visit& visit) {
    if (disks == 0) return;
    move(disks - 1, from, spare, to, visit);
    visit(from, to);
    move(disks - 1, spare, to, from, visit);
}

}  // namespace hanoi_detail

// Report moves that transfer all disks from peg 1 to peg 3.
template<class Visit>
void for_each_hanoi_move(int disks, Visit visit) {
    hanoi_detail::move(disks, 1, 3, 2, visit);
}

}  // namespace cp
#endif
