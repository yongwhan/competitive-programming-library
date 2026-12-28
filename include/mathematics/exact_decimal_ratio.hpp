// SPDX-License-Identifier: MIT
#ifndef CP_EXACT_DECIMAL_RATIO_HPP
#define CP_EXACT_DECIMAL_RATIO_HPP

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

namespace cp {

// Fixed-capacity nonnegative count, with nine decimal digits per limb.
template<std::size_t Limbs>
class DecimalCount {
    static_assert(Limbs > 0, "at least one limb is required");
    static constexpr std::uint64_t base = 1'000'000'000;
    std::array<std::uint32_t, Limbs> digits_{};

public:
    explicit DecimalCount(std::uint32_t value = 0) {
        for (auto& digit : digits_) {
            digit = value % base;
            value /= base;
        }
        assert(value == 0);
    }

    bool operator<(const DecimalCount& other) const {
        for (auto i = Limbs; i > 0; --i) {
            if (digits_[i - 1] != other.digits_[i - 1]) return digits_[i - 1] < other.digits_[i - 1];
        }
        return false;
    }

    DecimalCount& operator+=(const DecimalCount& other) {
        std::uint64_t carry = 0;
        for (std::size_t i = 0; i < Limbs; ++i) {
            carry += std::uint64_t{digits_[i]} + other.digits_[i];
            digits_[i] = carry % base;
            carry /= base;
        }
        assert(carry == 0);
        return *this;
    }

    DecimalCount& operator-=(const DecimalCount& other) {
        assert(!(*this < other));
        std::int64_t borrow = 0;
        for (std::size_t i = 0; i < Limbs; ++i) {
            auto difference = std::int64_t{digits_[i]} - other.digits_[i] - borrow;
            borrow = difference < 0;
            if (borrow) difference += static_cast<std::int64_t>(base);
            digits_[i] = static_cast<std::uint32_t>(difference);
        }
        return *this;
    }

    DecimalCount& operator*=(std::uint64_t factor) {
        assert(factor <= std::numeric_limits<std::uint64_t>::max() / base);
        std::uint64_t carry = 0;
        for (auto& digit : digits_) {
            carry += digit * factor;
            digit = carry % base;
            carry /= base;
        }
        assert(carry == 0);
        return *this;
    }

    DecimalCount& operator/=(std::uint32_t divisor) {
        assert(divisor != 0);
        std::uint64_t remainder = 0;
        for (auto i = Limbs; i > 0; --i) {
            remainder = remainder * base + digits_[i - 1];
            digits_[i - 1] = remainder / divisor;
            remainder %= divisor;
        }
        return *this;
    }
};

// Print the ratio to six places with exact rounding, ties to even.
// Require 0 < denominator, numerator <= denominator * bound, and bound <= 9000.
// Limbs must also hold 2e6 times the numerator and (2e6 * bound + 1) times the denominator.
template<std::size_t Limbs>
std::string ratio_decimal_six(DecimalCount<Limbs> numerator,
                              const DecimalCount<Limbs>& denominator,
                              std::uint32_t bound) {
    assert(DecimalCount<Limbs>() < denominator && bound <= 9000);
    constexpr std::uint64_t scale = 1'000'000;
    numerator *= scale;
    std::uint64_t low = 0, high = bound * scale;
    while (low < high) {
        const auto mid = low + (high - low + 1) / 2;
        auto multiple = denominator;
        multiple *= mid;
        if (numerator < multiple) high = mid - 1;
        else low = mid;
    }
    auto midpoint = denominator;
    midpoint *= 2 * low + 1;
    numerator *= 2;
    if (midpoint < numerator || (!(numerator < midpoint) && low % 2 != 0)) ++low;
    const auto fraction = std::to_string(low % scale);
    return std::to_string(low / scale) + "." + std::string(6 - fraction.size(), '0') + fraction;
}

}  // namespace cp
#endif
