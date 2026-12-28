// SPDX-License-Identifier: MIT
#ifndef CP_MODULAR_POWER_HPP
#define CP_MODULAR_POWER_HPP
#include <cstdint>

namespace cp {

// Exact binary exponentiation for any 32-bit modulus greater than one.
template <std::uint32_t Mod>
constexpr std::uint32_t modular_power(std::uint64_t base, std::uint64_t exponent) {
    static_assert(Mod > 1, "modulus must be greater than one");
    base %= Mod;
    std::uint64_t result = 1;
    for (; exponent; exponent >>= 1, base = base*base%Mod)
        if (exponent & 1) result = result*base%Mod;
    return static_cast<std::uint32_t>(result);
}

} // namespace cp
#endif
