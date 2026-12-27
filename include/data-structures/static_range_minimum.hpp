// SPDX-License-Identifier: MIT
#ifndef CP_STATIC_RANGE_MINIMUM_HPP
#define CP_STATIC_RANGE_MINIMUM_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <utility>
#include <vector>

namespace cp {

// Static argmin with linear space and leftmost ties. All queries are nonempty.
template <class Value, class Less = std::less<>>
class StaticRangeMinimum {
public:
    explicit StaticRangeMinimum(std::vector<Value> values, Less less = {})
        : values_(std::move(values)), less_(std::move(less)),
          width_(values_.empty() ? 1 : 1 + highest_bit(values_.size())),
          suffix_(values_.size()) {
        if (values_.empty()) {
            return;
        }
        std::vector<std::size_t> minima, spine;
        spine.reserve(width_);
        for (std::size_t base = 0; base < values_.size();) {
            const auto length = std::min(width_, values_.size() - base);
            std::uint64_t mask = 0;
            spine.clear();
            for (std::size_t offset = 0; offset < length; ++offset) {
                const auto index = base + offset;
                while (!spine.empty() && less_(values_[index], values_[base + spine.back()])) {
                    mask ^= std::uint64_t{1} << spine.back();
                    spine.pop_back();
                }
                spine.push_back(offset);
                mask |= std::uint64_t{1} << offset;
                suffix_[index] = mask;
            }
            minima.push_back(base + spine.front());
            base += length;
        }

        levels_.push_back(std::move(minima));
        const auto blocks = levels_.front().size();
        for (std::size_t half = 1; half <= blocks / 2; half *= 2) {
            const auto& previous = levels_.back();
            std::vector<std::size_t> layer(blocks - 2 * half + 1);
            for (std::size_t i = 0; i < layer.size(); ++i) {
                layer[i] = better(previous[i], previous[i + half]);
            }
            levels_.push_back(std::move(layer));
        }
    }

    std::size_t argmin(std::size_t begin, std::size_t end) const {
        assert(begin < end && end <= values_.size());
        const auto first = begin / width_;
        const auto last = (end - 1) / width_;
        if (first == last) {
            return in_block(begin, end - 1);
        }

        auto result = better(in_block(begin, (first + 1) * width_ - 1),
                             in_block(last * width_, end - 1));
        if (const auto between = last - first - 1; between != 0) {
            const auto level = highest_bit(between);
            const auto length = std::size_t{1} << level;
            result = better(result, better(levels_[level][first + 1], levels_[level][last - length]));
        }
        return result;
    }

    typename std::vector<Value>::const_reference minimum(std::size_t begin, std::size_t end) const {
        return values_[argmin(begin, end)];
    }

private:
    static std::size_t highest_bit(std::uint64_t bits) {
        std::size_t result = 0;
        for (int shift = 32; shift != 0; shift /= 2) {
            if (const auto high = bits >> shift; high != 0) {
                bits = high;
                result += shift;
            }
        }
        return result;
    }

    std::size_t better(std::size_t a, std::size_t b) const {
        const auto first = std::min(a, b);
        const auto second = std::max(a, b);
        return less_(values_[second], values_[first]) ? second : first;
    }

    std::size_t in_block(std::size_t begin, std::size_t last) const {
        const auto offset = begin % width_;
        const auto mask = suffix_[last] & (~std::uint64_t{0} << offset);
        return begin - offset + highest_bit(mask & (std::uint64_t{0} - mask));
    }

    std::vector<Value> values_;
    Less less_;
    std::size_t width_;
    std::vector<std::uint64_t> suffix_;
    std::vector<std::vector<std::size_t>> levels_;
};

}  // namespace cp
#endif
