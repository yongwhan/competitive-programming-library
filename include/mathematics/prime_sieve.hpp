// SPDX-License-Identifier: MIT
#ifndef CP_PRIME_SIEVE_HPP
#define CP_PRIME_SIEVE_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {

// Linear sieve of smallest prime factors on a bounded integer range.
class PrimeSieve {
public:
    explicit PrimeSieve(std::uint32_t limit)
        : factor_(static_cast<std::size_t>(limit) + 1) {
        for (std::size_t i = 2; i < factor_.size(); ++i) {
            if (factor_[i] == 0) {
                factor_[i] = static_cast<std::uint32_t>(i);
                primes_.push_back(factor_[i]);
            }
            for (const auto prime : primes_) {
                if (prime > factor_[i] || prime > limit / i) {
                    break;
                }
                factor_[i * prime] = prime;
            }
        }
    }

    const std::vector<std::uint32_t>& primes() const { return primes_; }

    bool is_prime(std::uint32_t n) const {
        assert(n < factor_.size());
        return n >= 2 && factor_[n] == n;
    }

    std::uint32_t smallest_prime_factor(std::uint32_t n) const {
        assert(n >= 2 && n < factor_.size());
        return factor_[n];
    }

    std::uint32_t divisor_count(std::uint32_t n) const {
        assert(n >= 1 && n < factor_.size());
        std::uint32_t result = 1;
        while (n > 1) {
            const auto prime = factor_[n];
            std::uint32_t exponent = 0;
            do {
                n /= prime;
                ++exponent;
            } while (factor_[n] == prime);
            result *= exponent + 1;
        }
        return result;
    }

private:
    std::vector<std::uint32_t> factor_;
    std::vector<std::uint32_t> primes_;
};

}  // namespace cp
#endif
