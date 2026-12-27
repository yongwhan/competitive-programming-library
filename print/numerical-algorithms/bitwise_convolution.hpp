// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_BITWISE_CONVOLUTION_HPP
#define CP_PRINT_BITWISE_CONVOLUTION_HPP
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {
enum class BitwiseConvolution { And, Or, Xor };

inline std::vector<std::uint32_t> bitwise_convolution(
    std::vector<std::uint32_t> a, std::vector<std::uint32_t> b,
    BitwiseConvolution operation, std::uint32_t modulus = 998244353) {
    using Op = BitwiseConvolution;
    auto n = a.size();
    std::uint64_t mod = modulus;
    auto transform = [&](auto& x, bool inverse) {
        for (std::size_t half = 1; half < n; half *= 2) {
            for (std::size_t block = 0; block < n; block += 2*half) {
                for (std::size_t j = block; j < block+half; ++j) {
                    auto& lo = x[j];
                    auto& hi = x[j+half];
                    if (operation == Op::And) lo = (lo + (inverse ? mod-hi : hi)) % mod;
                    else if (operation == Op::Or) hi = (hi + (inverse ? mod-lo : lo)) % mod;
                    else {
                        auto sum = (lo + std::uint64_t{hi}) % mod;
                        hi = (lo + mod - hi) % mod;
                        lo = sum;
                    }
                }
            }
        }
    };
    for (auto& v : a) v %= mod;
    for (auto& v : b) v %= mod;
    transform(a, false);
    transform(b, false);
    for (std::size_t i = 0; i < n; ++i) a[i] = std::uint64_t{a[i]} * b[i] % mod;
    transform(a, true);
    if (operation == Op::Xor) {
        std::uint64_t scale = 1;
        for (auto size = n; size > 1; size /= 2) scale = scale * ((mod+1)/2) % mod;
        for (auto& v : a) v = v * scale % mod;
    }
    return a;
}
} // namespace cp
#endif
