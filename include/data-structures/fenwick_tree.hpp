// SPDX-License-Identifier: MIT

#ifndef CP_FENWICK_TREE_HPP
#define CP_FENWICK_TREE_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace cp {

class FenwickTree {
public:
    // The count elements start at zero. Updates and sums must fit in int64_t.
    explicit FenwickTree(std::size_t count) : sums_(count + 1) {}

    // Build all Fenwick blocks in linear time.
    explicit FenwickTree(const std::vector<std::int64_t>& values) : FenwickTree(values.size()) {
        for (std::size_t index = 1; index < sums_.size(); ++index) {
            sums_[index] += values[index - 1];
            const auto step = low_bit(index);
            if (step < sums_.size() - index) {
                sums_[index + step] += sums_[index];
            }
        }
    }

    void add(std::size_t position, std::int64_t delta) {
        assert(position < sums_.size() - 1);
        for (std::size_t index = position + 1; index < sums_.size(); index += low_bit(index)) {
            sums_[index] += delta;
        }
    }

    // Sum of elements in [0, end).
    std::int64_t prefix_sum(std::size_t end) const {
        assert(end < sums_.size());
        std::int64_t total = 0;
        for (std::size_t index = end; index > 0; index -= low_bit(index)) {
            total += sums_[index];
        }
        return total;
    }

    // Sum of elements in [begin, end).
    std::int64_t range_sum(std::size_t begin, std::size_t end) const {
        assert(begin <= end);
        return prefix_sum(end) - prefix_sum(begin);
    }

    // Treat each nonnegative value as a multiplicity and find the zero-based rank.
    std::optional<std::size_t> find_by_order(std::int64_t rank) const {
        const auto count = sums_.size() - 1;
        if (rank < 0 || count == 0) {
            return std::nullopt;
        }
        std::size_t step = 1;
        while (step <= count / 2) {
            step *= 2;
        }
        std::size_t end = 0;
        for (; step > 0; step /= 2) {
            if (step <= count - end && sums_[end + step] <= rank) {
                end += step;
                rank -= sums_[end];
            }
        }
        if (end == count) {
            return std::nullopt;
        }
        return end;
    }

private:
    static std::size_t low_bit(std::size_t index) {
        return index & (std::size_t{0} - index);
    }

    std::vector<std::int64_t> sums_;
};

}  // namespace cp

#endif
