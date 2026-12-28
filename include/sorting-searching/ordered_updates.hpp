// SPDX-License-Identifier: MIT
#ifndef CP_ORDERED_UPDATES_HPP
#define CP_ORDERED_UPDATES_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <optional>
#include <set>
#include <utility>
#include <vector>

#include "data-structures/fenwick_tree.hpp"

namespace cp {

class BudgetMultiset {
public:
    explicit BudgetMultiset(const std::vector<std::int64_t>& prices)
        : prices_(prices.begin(), prices.end()) {}

    std::optional<std::int64_t> remove_at_most(std::int64_t budget) {
        const auto upper = prices_.upper_bound(budget);
        if (upper == prices_.begin()) return std::nullopt;
        const auto chosen = std::prev(upper);
        const auto price = *chosen;
        prices_.erase(chosen);
        return price;
    }

private:
    std::multiset<std::int64_t> prices_;
};

class LargestGapAfterInsert {
public:
    explicit LargestGapAfterInsert(std::int64_t end) : points_{0, end}, lengths_{end} {
        assert(end > 0);
    }

    // Insert strictly between the initial endpoints. Repeated insertions are harmless.
    std::int64_t insert(std::int64_t point) {
        assert(0 < point && point < *points_.rbegin());
        const auto [at, inserted] = points_.insert(point);
        if (inserted) {
            const auto left = *std::prev(at), right = *std::next(at);
            lengths_.erase(lengths_.find(right - left));
            lengths_.insert(point - left);
            lengths_.insert(right - point);
        }
        return *lengths_.rbegin();
    }

private:
    std::set<std::int64_t> points_;
    std::multiset<std::int64_t> lengths_;
};

// Track left-to-right passes needed to collect 1..n from a permutation.
class CollectingRounds {
public:
    explicit CollectingRounds(std::vector<int> permutation)
        : permutation_(std::move(permutation)), positions_(permutation_.size() + 1) {
        for (std::size_t i = 0; i < permutation_.size(); ++i) positions_[permutation_[i]] = i;
        result_ = !permutation_.empty();
        for (int v = 1; v < static_cast<int>(permutation_.size()); ++v) result_ += broken(v);
    }

    int rounds() const { return result_; }

    int swap_positions(std::size_t i, std::size_t j) {
        const auto a = permutation_[i], b = permutation_[j];
        std::array<int, 4> affected{a - 1, a, b - 1, b};
        std::sort(affected.begin(), affected.end());
        const auto end = std::unique(affected.begin(), affected.end());
        for (auto it = affected.begin(); it != end; ++it) result_ -= broken(*it);
        std::swap(permutation_[i], permutation_[j]);
        std::swap(positions_[a], positions_[b]);
        for (auto it = affected.begin(); it != end; ++it) result_ += broken(*it);
        return result_;
    }

private:
    bool broken(int value) const {
        return value > 0 && value < static_cast<int>(permutation_.size())
               && positions_[value] > positions_[value + 1];
    }

    std::vector<int> permutation_;
    std::vector<std::size_t> positions_;
    int result_;
};

// One-based labels. Skip 'skipped' live people before each removal.
inline std::vector<std::size_t> josephus_elimination_order(std::size_t count,
                                                          std::uint64_t skipped) {
    FenwickTree live(std::vector<std::int64_t>(count, 1));
    std::vector<std::size_t> result;
    result.reserve(count);
    std::size_t position = 0;
    for (auto left = count; left > 0; --left) {
        position %= left;
        const auto offset = static_cast<std::size_t>(skipped % left);
        position = offset < left - position ? position + offset : offset - (left - position);
        const auto chosen = *live.find_by_order(static_cast<std::int64_t>(position));
        result.push_back(chosen + 1);
        live.add(chosen, -1);
    }
    return result;
}

}  // namespace cp
#endif
