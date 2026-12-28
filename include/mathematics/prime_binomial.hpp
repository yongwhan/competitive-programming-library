// SPDX-License-Identifier: MIT
#ifndef CP_PRIME_BINOMIAL_HPP
#define CP_PRIME_BINOMIAL_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {

// Factorial tables for a supplied prime modulus, with Lucas's theorem for large n.
class PrimeBinomial {
public:
    PrimeBinomial(std::uint32_t prime, std::uint64_t max_n) : prime_(prime) {
        assert(prime_ >= 2);
        const auto limit = static_cast<std::size_t>(std::min(max_n, std::uint64_t{prime_ - 1}));
        factorial_.resize(limit + 1, 1);
        inverse_.resize(limit + 1, 1);
        for (std::size_t i = 1; i <= limit; ++i) {
            factorial_[i] = multiply(factorial_[i - 1], static_cast<std::uint32_t>(i));
        }
        auto base = factorial_[limit];
        for (auto exponent = prime_ - 2; exponent > 0; exponent /= 2) {
            if (exponent % 2 != 0) {
                inverse_[limit] = multiply(inverse_[limit], base);
            }
            base = multiply(base, base);
        }
        for (auto i = limit; i > 0; --i) {
            inverse_[i - 1] = multiply(inverse_[i], static_cast<std::uint32_t>(i));
        }
    }

    // These two accessors require n within the precomputed table.
    std::uint32_t factorial(std::size_t n) const {
        assert(n < factorial_.size());
        return factorial_[n];
    }

    std::uint32_t inverse_factorial(std::size_t n) const {
        assert(n < inverse_.size());
        return inverse_[n];
    }

    std::uint32_t choose(std::uint64_t n, std::uint64_t k) const {
        if (k > n) {
            return 0;
        }
        std::uint32_t result = 1;
        while (n > 0) {
            const auto a = static_cast<std::size_t>(n % prime_);
            const auto b = static_cast<std::size_t>(k % prime_);
            assert(a < factorial_.size());
            if (b > a) {
                return 0;
            }
            result = multiply(result, multiply(factorial_[a], multiply(inverse_[b], inverse_[a - b])));
            n /= prime_;
            k /= prime_;
        }
        return result;
    }

private:
    std::uint32_t multiply(std::uint32_t a, std::uint32_t b) const {
        return static_cast<std::uint32_t>((std::uint64_t{a} * b) % prime_);
    }

    std::uint32_t prime_;
    std::vector<std::uint32_t> factorial_;
    std::vector<std::uint32_t> inverse_;
};

namespace counting_detail {

template<std::uint32_t Mod>
std::uint32_t multiply(std::uint64_t a, std::uint64_t b) {
    return static_cast<std::uint32_t>(a * b % Mod);
}

template<std::uint32_t Mod>
std::uint32_t add(std::uint32_t a, std::uint32_t b) {
    const auto sum = std::uint64_t{a} + b;
    return static_cast<std::uint32_t>(sum < Mod ? sum : sum - Mod);
}

template<std::uint32_t Mod>
std::uint32_t subtract(std::uint32_t a, std::uint32_t b) {
    return a >= b ? a - b : Mod - (b - a);
}

// Fast path when n is known to be within the precomputed factorial table.
template<std::uint32_t Mod>
std::uint32_t choose(const PrimeBinomial& table, std::size_t n, std::size_t k) {
    if (k > n) return 0;
    return multiply<Mod>(table.factorial(n),
        multiply<Mod>(table.inverse_factorial(k), table.inverse_factorial(n - k)));
}

template<std::uint32_t Mod>
void add_signed(std::uint32_t& total, std::uint32_t term, std::size_t parity) {
    total = parity % 2 == 0 ? add<Mod>(total, term) : subtract<Mod>(total, term);
}

}  // namespace counting_detail

}  // namespace cp
#endif
