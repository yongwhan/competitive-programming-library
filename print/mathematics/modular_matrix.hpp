// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_MODULAR_MATRIX_HPP
#define CP_PRINT_MODULAR_MATRIX_HPP
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {
using std::min;
template<std::uint32_t Mod>
class ModularMatrix {
    static_assert(0 < Mod && Mod <= 1000000007);
    std::size_t n;
    std::vector<std::uint32_t> data;
public:
    explicit ModularMatrix(std::size_t n) : n(n), data(n*n) {}
    std::size_t size() const { return n; }
    std::uint32_t& operator()(std::size_t i, std::size_t j) { return data[i*n+j]; }
    std::uint32_t operator()(std::size_t i, std::size_t j) const { return data[i*n+j]; }

    ModularMatrix operator*(const ModularMatrix& b) const {
        ModularMatrix result(n);
        std::vector<std::uint64_t> sum(n);
        for (std::size_t i = 0; i < n; ++i) {
            std::fill(sum.begin(), sum.end(), 0);
            // Sixteen products plus one residue fit in uint64 under this modulus bound.
            for (std::size_t base = 0; base < n; base += 16) {
                for (std::size_t k = base; k < min(base+16,n); ++k) {
                    std::uint64_t a = (*this)(i,k);
                    for (std::size_t j = 0; j < n; ++j) sum[j] += a * b(k,j);
                }
                for (auto& value : sum) value %= Mod;
            }
            for (std::size_t j = 0; j < n; ++j) result(i,j) = sum[j];
        }
        return result;
    }

    ModularMatrix pow(std::uint64_t exponent) const {
        ModularMatrix result(n), base = *this;
        for (std::size_t i = 0; i < n; ++i) result(i,i) = 1 % Mod;
        while (exponent) {
            if (exponent & 1) result = result * base;
            exponent >>= 1;
            if (exponent) base = base * base;
        }
        return result;
    }
};
} // namespace cp
#endif
