// SPDX-License-Identifier: MIT
#ifndef CP_MODULAR_COMBINATORICS_HPP
#define CP_MODULAR_COMBINATORICS_HPP

#include <cstddef>
#include <cstdint>

#include "mathematics/modular_power.hpp"
#include "mathematics/prime_binomial.hpp"

namespace cp {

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

// Sequences of length n using every one of symbols distinguished symbols.
template<std::uint32_t Mod>
std::uint32_t surjective_sequence_count(std::size_t n, std::size_t symbols) {
    using namespace counting_detail;
    if (symbols > n) return 0;
    const PrimeBinomial table(Mod, symbols);
    std::uint32_t total = 0;
    for (std::size_t i = 0; i <= symbols; ++i) {
        add_signed<Mod>(total, multiply<Mod>(choose<Mod>(table, symbols, i), modular_power<Mod>(i, n)),
            symbols - i);
    }
    return total;
}

}  // namespace cp
#endif
