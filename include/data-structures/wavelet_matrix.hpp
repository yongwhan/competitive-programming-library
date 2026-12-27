// SPDX-License-Identifier: MIT
#ifndef CP_WAVELET_MATRIX_HPP
#define CP_WAVELET_MATRIX_HPP

#include <algorithm>
#include <bitset>
#include <cassert>
#include <cstddef>
#include <vector>

namespace cp {

// Static order statistics on half-open ranges of a sequence.
template<class T>
class WaveletMatrix {
public:
    explicit WaveletMatrix(const std::vector<T>& values)
        : size_(values.size()), alphabet_(values) {
        std::sort(alphabet_.begin(), alphabet_.end());
        alphabet_.erase(std::unique(alphabet_.begin(), alphabet_.end(),
                                   [](const T& a, const T& b) { return !(a < b) && !(b < a); }),
                        alphabet_.end());
        if (alphabet_.size() < 2) {
            return;
        }
        std::vector<std::size_t> ranks;
        ranks.reserve(size_);
        for (const auto& value : values) {
            ranks.push_back(code(value));
        }
        std::size_t bits = 0;
        for (auto last = alphabet_.size() - 1; last != 0; last >>= 1) {
            ++bits;
        }
        std::vector<std::size_t> next(size_);
        levels_.reserve(bits);
        const auto blocks = size_ / block_size + (size_ % block_size != 0);
        for (std::size_t bit = bits; bit-- > 0;) {
            auto& level = levels_.emplace_back(blocks);
            for (std::size_t i = 0; i < size_; ++i) {
                level.words[i / block_size][i % block_size] = ((ranks[i] >> bit) & 1) != 0;
            }
            for (std::size_t i = 0; i < blocks; ++i) {
                level.prefix[i + 1] = level.prefix[i] + level.words[i].count();
            }
            level.zeros = size_ - level.prefix.back();
            auto zero = std::size_t{0};
            auto one = level.zeros;
            for (const auto rank : ranks) {
                auto& target = ((rank >> bit) & 1) == 0 ? zero : one;
                next[target++] = rank;
            }
            ranks.swap(next);
        }
    }

    std::size_t size() const { return size_; }

    T kth(std::size_t begin, std::size_t end, std::size_t k) const {
        assert(begin <= end && end <= size_ && k < end - begin);
        std::size_t rank = 0;
        for (const auto& level : levels_) {
            const auto first_one = level.ones_before(begin);
            const auto last_one = level.ones_before(end);
            const auto zeros = (end - begin) - (last_one - first_one);
            rank <<= 1;
            if (k < zeros) {
                begin -= first_one;
                end -= last_one;
            } else {
                k -= zeros;
                rank |= 1;
                begin = level.zeros + first_one;
                end = level.zeros + last_one;
            }
        }
        return alphabet_[rank];
    }

    std::size_t count_less(std::size_t begin, std::size_t end, const T& upper) const {
        assert(begin <= end && end <= size_);
        return count_below_code(begin, end, code(upper));
    }

    std::size_t count(std::size_t begin, std::size_t end, const T& value) const {
        assert(begin <= end && end <= size_);
        const auto rank = code(value);
        if (rank == alphabet_.size() || value < alphabet_[rank]) {
            return 0;
        }
        return count_below_code(begin, end, rank + 1) - count_below_code(begin, end, rank);
    }

private:
    static constexpr std::size_t block_size = 64;

    struct Level {
        explicit Level(std::size_t blocks) : words(blocks), prefix(blocks + 1) {}

        std::size_t ones_before(std::size_t end) const {
            const auto block = end / block_size;
            const auto offset = end % block_size;
            if (offset == 0) {
                return prefix[block];
            }
            return prefix[block] + (words[block] << (block_size - offset)).count();
        }

        std::vector<std::bitset<block_size>> words;
        std::vector<std::size_t> prefix;
        std::size_t zeros = 0;
    };

    std::size_t code(const T& value) const {
        return static_cast<std::size_t>(
            std::lower_bound(alphabet_.begin(), alphabet_.end(), value) - alphabet_.begin());
    }

    std::size_t count_below_code(std::size_t begin, std::size_t end, std::size_t bound) const {
        if (bound == alphabet_.size()) {
            return end - begin;
        }
        std::size_t count = 0;
        auto bit = levels_.size();
        for (const auto& level : levels_) {
            --bit;
            const auto first_one = level.ones_before(begin);
            const auto last_one = level.ones_before(end);
            if (((bound >> bit) & 1) == 0) {
                begin -= first_one;
                end -= last_one;
            } else {
                count += (end - begin) - (last_one - first_one);
                begin = level.zeros + first_one;
                end = level.zeros + last_one;
            }
        }
        return count;
    }

    std::size_t size_;
    std::vector<T> alphabet_;
    std::vector<Level> levels_;
};

}  // namespace cp
#endif
