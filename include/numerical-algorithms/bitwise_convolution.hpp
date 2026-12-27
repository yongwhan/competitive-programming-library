// SPDX-License-Identifier: MIT
#ifndef CP_BITWISE_CONVOLUTION_HPP
#define CP_BITWISE_CONVOLUTION_HPP

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace cp {

enum class BitwiseConvolution { And, Or, Xor };

// Result[k] sums a[i] * b[j] over all pairs with (i OP j) == k, modulo modulus.
inline std::vector<std::uint32_t> bitwise_convolution(
    std::vector<std::uint32_t> a, std::vector<std::uint32_t> b,
    BitwiseConvolution operation, std::uint32_t modulus = 998244353) {
    const auto n = a.size();
    if (n != b.size() || (n != 0 && (n & (n - 1)) != 0)) {
        throw std::invalid_argument("bitwise convolution requires equal power-of-two lengths");
    }
    if (modulus < 2 || (operation == BitwiseConvolution::Xor && modulus % 2 == 0)) {
        throw std::invalid_argument("bitwise convolution requires modulus >= 2 and odd for XOR");
    }

    const auto add = [modulus](std::uint32_t x, std::uint32_t y) {
        const std::uint64_t sum = static_cast<std::uint64_t>(x) + y;
        return static_cast<std::uint32_t>(sum >= modulus ? sum - modulus : sum);
    };
    const auto subtract = [modulus](std::uint32_t x, std::uint32_t y) {
        return x >= y ? x - y : modulus - (y - x);
    };
    const auto transform = [&](std::vector<std::uint32_t>& values, bool inverse) {
        for (std::size_t half = 1; half < n; half *= 2) {
            for (std::size_t block = 0; block < n; block += 2 * half) {
                for (std::size_t j = block; j < block + half; ++j) {
                    auto& low = values[j];
                    auto& high = values[j + half];
                    switch (operation) {
                        case BitwiseConvolution::And:
                            low = inverse ? subtract(low, high) : add(low, high);
                            break;
                        case BitwiseConvolution::Or:
                            high = inverse ? subtract(high, low) : add(high, low);
                            break;
                        case BitwiseConvolution::Xor: {
                            const auto difference = subtract(low, high);
                            low = add(low, high);
                            high = difference;
                            break;
                        }
                    }
                }
            }
        }
    };
    for (std::size_t i = 0; i < n; ++i) {
        a[i] %= modulus;
        b[i] %= modulus;
    }
    transform(a, false);
    transform(b, false);
    for (std::size_t i = 0; i < n; ++i) {
        a[i] = static_cast<std::uint32_t>(static_cast<std::uint64_t>(a[i]) * b[i] % modulus);
    }
    transform(a, true);
    if (operation == BitwiseConvolution::Xor) {
        const std::uint64_t inverse_two = (static_cast<std::uint64_t>(modulus) + 1) / 2;
        std::uint64_t inverse_n = 1;
        for (std::size_t length = n; length > 1; length /= 2) {
            inverse_n = inverse_n * inverse_two % modulus;
        }
        for (auto& value : a) {
            value = static_cast<std::uint32_t>(value * inverse_n % modulus);
        }
    }
    return a;
}

}  // namespace cp
#endif
