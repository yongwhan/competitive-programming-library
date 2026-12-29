// SPDX-License-Identifier: MIT
#ifndef CP_XOR_BASIS_HPP
#define CP_XOR_BASIS_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {

namespace xor_basis_detail {

// The low word selects the pivot. Higher bits, when present, track the same XOR operations.
template<class Word>
bool insert_pivot(Word& value, std::array<Word, 32>& pivots) {
    while (const auto low = static_cast<std::uint32_t>(value)) {
#if defined(__GNUC__) || defined(__clang__)
        const auto bit = 31 - __builtin_clz(low);
#else
        unsigned bit = 0;
        for (auto remaining = low; remaining > 1; remaining >>= 1) ++bit;
#endif
        if (pivots[bit] == 0) {
            pivots[bit] = value;
            return true;
        }
        value ^= pivots[bit];
    }
    return false;
}

}  // namespace xor_basis_detail

// A basis for the subset xors of indexed 32-bit values.
class XorBasis {
public:
    bool insert(std::uint32_t value) {
        ++insertions_;
        if (!xor_basis_detail::insert_pivot(value, pivot_)) return false;
        ++rank_;
        return true;
    }

    std::uint64_t distinct_count() const { return std::uint64_t{1} << rank_; }

    std::uint32_t maximum_xor() const {
        std::uint32_t result = 0;
        for (auto i = pivot_.size(); i-- > 0;) result = std::max(result, result ^ pivot_[i]);
        return result;
    }

    // Include duplicates by indexed subset. Return at most limit values.
    std::vector<std::uint32_t> smallest_subset_xors(std::size_t limit) const {
        if (limit == 0) return {};
        auto reduced = pivot_;
        std::vector<std::uint32_t> ascending;
        for (std::size_t bit = 0; bit < reduced.size(); ++bit) {
            if (reduced[bit] == 0) continue;
            ascending.push_back(reduced[bit]);
            for (auto high = bit + 1; high < reduced.size(); ++high) {
                if (reduced[high] >> bit & 1u) reduced[high] ^= reduced[bit];
            }
        }

        // All distinct xors have the same multiplicity. Saturate it at the output cap.
        std::size_t copies = 1;
        for (auto dependent = insertions_ - rank_; dependent > 0 && copies < limit; --dependent) {
            copies = copies > limit / 2 ? limit : 2 * copies;
        }
        const auto needed = 1 + (limit - 1) / copies;
        const auto count = std::min<std::uint64_t>(needed, distinct_count());
        std::vector<std::uint32_t> result;
        result.reserve(count == needed ? limit : count * copies);
        for (std::uint64_t ordinal = 0; ordinal < count; ++ordinal) {
            std::uint32_t value = 0;
            auto bits = ordinal;
            for (std::size_t i = 0; bits != 0; ++i, bits >>= 1) {
                if (bits & 1u) value ^= ascending[i];
            }
            result.insert(result.end(), std::min(copies, limit - result.size()), value);
        }
        return result;
    }

private:
    std::array<std::uint32_t, 32> pivot_{};
    std::size_t insertions_ = 0;
    unsigned rank_ = 0;
};

}  // namespace cp
#endif
