// SPDX-License-Identifier: MIT
#ifndef CP_INTRODUCTORY_EXHAUSTIVE_SEARCH_HPP
#define CP_INTRODUCTORY_EXHAUSTIVE_SEARCH_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iterator>
#include <numeric>
#include <string>
#include <string_view>
#include <vector>

namespace cp {

namespace exhaustive_detail {

inline std::vector<std::int64_t> subset_sums(const std::vector<std::int64_t>& weights,
                                              std::size_t first, std::size_t last) {
    std::vector<std::int64_t> sums{0};
    sums.reserve(std::size_t{1} << (last - first));
    for (; first < last; ++first) {
        const auto size = sums.size();
        for (std::size_t i = 0; i < size; ++i) sums.push_back(sums[i] + weights[first]);
    }
    return sums;
}

inline int place_queens(const std::array<unsigned, 8>& open, int row, unsigned columns,
                        unsigned diagonal_left, unsigned diagonal_right) {
    if (row == 8) return 1;
    auto available = open[row] & ~(columns | diagonal_left | diagonal_right);
    int count = 0;
    while (available != 0) {
        const auto bit = available & (0u - available);
        available ^= bit;
        count += place_queens(open, row + 1, columns | bit,
                               (diagonal_left | bit) << 1, (diagonal_right | bit) >> 1);
    }
    return count;
}

class GridDescriptionSearch {
public:
    explicit GridDescriptionSearch(std::string_view path) {
        assert(path.size() == directions_.size());
        constexpr std::string_view letters = "UDLR";
        for (std::size_t i = 0; i < path.size(); ++i) {
            if (path[i] == '?') directions_[i] = -1;
            else {
                const auto direction = letters.find(path[i]);
                assert(direction != std::string_view::npos);
                directions_[i] = static_cast<int>(direction);
            }
        }
        for (int i = 0; i < stride; ++i) {
            used_[i] = used_[(stride - 1) * stride + i] = true;
            used_[i * stride] = used_[i * stride + stride - 1] = true;
        }
    }

    int count() { return walk(stride + 1, 0); }

private:
    static constexpr int stride = 9;
    static constexpr int finish = 7 * stride + 1;
    inline static constexpr std::array<int, 4> delta{-stride, stride, -1, 1};
    std::array<bool, stride * stride> used_{};
    std::array<int, 48> directions_{};

    int walk(int at, std::size_t step) {
        if (at == finish) return step == directions_.size();
        if (step == directions_.size()) return 0;
        const bool up = used_[at - stride], down = used_[at + stride];
        const bool left = used_[at - 1], right = used_[at + 1];
        // Crossing the remaining region here would split it into two pieces.
        if ((up && down && !left && !right) || (left && right && !up && !down)) return 0;

        used_[at] = true;
        int result = 0;
        const auto fixed = directions_[step];
        if (fixed >= 0) {
            const auto next = at + delta[fixed];
            if (!used_[next]) result = walk(next, step + 1);
        } else {
            for (const auto change : delta) {
                const auto next = at + change;
                if (!used_[next]) result += walk(next, step + 1);
            }
        }
        used_[at] = false;
        return result;
    }
};

}  // namespace exhaustive_detail

// Minimum difference of two groups of nonnegative weights, at most 20 items.
inline std::int64_t minimum_weight_partition_difference(const std::vector<std::int64_t>& weights) {
    assert(weights.size() <= 20);
    const auto middle = weights.size() / 2;
    const auto first = exhaustive_detail::subset_sums(weights, 0, middle);
    auto second = exhaustive_detail::subset_sums(weights, middle, weights.size());
    std::sort(second.begin(), second.end());
    const auto total = std::accumulate(weights.begin(), weights.end(), std::int64_t{0});
    auto best = total;
    for (auto sum : first) {
        const auto at = std::lower_bound(second.begin(), second.end(), total / 2 - sum);
        if (at != second.end()) best = std::min(best, std::abs(total - 2 * (sum + *at)));
        if (at != second.begin()) best = std::min(best, std::abs(total - 2 * (sum + *std::prev(at))));
    }
    return best;
}

// Count indexed subsets with the requested sum, for at most 40 weights.
inline std::uint64_t count_subsets_with_sum(const std::vector<std::int64_t>& weights,
                                            std::int64_t target) {
    assert(weights.size() <= 40);
    const auto middle = weights.size() / 2;
    auto left = exhaustive_detail::subset_sums(weights, 0, middle);
    auto right = exhaustive_detail::subset_sums(weights, middle, weights.size());
    std::sort(left.begin(), left.end());
    std::sort(right.begin(), right.end());
    std::size_t a = 0, b = right.size();
    std::uint64_t count = 0;
    while (a < left.size() && b > 0) {
        const auto sum = left[a] + right[b - 1];
        if (sum < target) ++a;
        else if (sum > target) --b;
        else {
            const auto first = a, last = b;
            while (a < left.size() && left[a] == left[first]) ++a;
            while (b > 0 && right[b - 1] == right[last - 1]) --b;
            count += std::uint64_t{a - first} * (last - b);
        }
    }
    return count;
}

inline int count_eight_queens(const std::array<std::string, 8>& board, char blocked) {
    std::array<unsigned, 8> open{};
    for (std::size_t r = 0; r < board.size(); ++r) {
        for (std::size_t c = 0; c < board.size(); ++c) {
            if (board[r][c] != blocked) open[r] |= 1u << c;
        }
    }
    return exhaustive_detail::place_queens(open, 0, 0, 0, 0);
}

inline int count_grid_path_descriptions(std::string_view path) {
    return exhaustive_detail::GridDescriptionSearch(path).count();
}

}  // namespace cp
#endif
