// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "mathematics/prime_binomial.hpp"
#include "numerical-algorithms/modular_convolution.hpp"

namespace {
constexpr std::uint32_t mod = 998244353;

std::uint32_t multiply(std::uint32_t a, std::uint32_t b) {
    return std::uint64_t{a} * b % mod;
}

void append_outside_samples(const std::vector<std::uint32_t>& weighted,
                            std::uint32_t start, std::size_t count,
                            std::vector<std::uint32_t>& result) {
    const auto n = weighted.size();
    const auto first_difference = static_cast<std::uint32_t>(start - n + 1);
    std::vector<std::uint32_t> reciprocals(n + count - 1, 1);
    std::uint32_t prefix = 1;
    std::uint32_t product = 1;
    for (std::size_t i = 0; i < reciprocals.size(); ++i) {
        reciprocals[i] = prefix;
        prefix = multiply(prefix, first_difference + i);
        if (i + 1 == n) product = prefix;
    }

    auto inverse = cp::modular_power<mod>(prefix, mod - 2);
    for (auto i = reciprocals.size(); i-- > 0;) {
        reciprocals[i] = multiply(reciprocals[i], inverse);
        inverse = multiply(inverse, first_difference + i);
    }
    const auto sums = cp::convolve_mod(weighted, reciprocals);
    for (std::size_t i = 0; i < count; ++i) {
        result.push_back(multiply(product, sums[n - 1 + i]));
        if (i + 1 < count) product = multiply(multiply(product, start + i + 1), reciprocals[i]);
    }
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n, count;
    std::uint32_t start;
    if (!(std::cin >> n >> count >> start)) return 0;
    std::vector<std::uint32_t> values(n), weighted(n);
    for (auto& value : values) std::cin >> value;
    const cp::PrimeBinomial factorials(mod, n - 1);
    for (std::size_t i = 0; i < n; ++i) {
        const auto opposite = n - 1 - i;
        const auto product = multiply(multiply(values[i], factorials.inverse_factorial(i)),
                                      factorials.inverse_factorial(opposite));
        weighted[i] = opposite % 2 != 0 && product != 0 ? mod - product : product;
    }

    std::vector<std::uint32_t> result;
    result.reserve(count);
    while (result.size() < count) {
        // Copy known values directly to avoid zero denominators. Split on field wraparound.
        if (start < n) {
            const auto take = std::min(count - result.size(), n - start);
            result.insert(result.end(), values.begin() + start, values.begin() + start + take);
            start += take;
        } else {
            const auto take = std::min(count - result.size(), static_cast<std::size_t>(mod - start));
            append_outside_samples(weighted, start, take, result);
            start = (start + take) % mod;
        }
    }
    for (std::size_t i = 0; i < count; ++i) {
        std::cout << result[i] << (i + 1 == count ? '\n' : ' ');
    }
}
