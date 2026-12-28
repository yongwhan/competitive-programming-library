// SPDX-License-Identifier: MIT
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "numerical-algorithms/formal_series_composition.hpp"
#include "numerical-algorithms/polynomial_arithmetic.hpp"

namespace {

constexpr std::uint32_t modulus = 998244353;
using Series = std::vector<std::uint32_t>;
using Clock = std::chrono::steady_clock;

template <typename Operation>
auto measure(const std::string& name, std::size_t size, Operation run) {
    const auto start = Clock::now();
    auto result = run();
    const auto end = Clock::now();
    const auto milliseconds = std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << name << " n=" << size << ' ' << std::fixed << std::setprecision(2)
              << milliseconds << " ms\n";
    return result;
}

Series dense(std::size_t size, std::mt19937& random) {
    Series values(size);
    for (auto& value : values) {
        value = 1 + random() % (modulus - 1);
    }
    return values;
}

// A straightforward baseline that uses the same modular convolution backend.
Series convolution_horner(const Series& outer, const Series& inner, std::size_t size) {
    Series result{0};
    for (auto coefficient = outer.rbegin(); coefficient != outer.rend(); ++coefficient) {
        result = cp::convolve_mod(result, inner);
        result.resize(std::min(result.size(), size));
        result[0] = (result[0] + *coefficient) % modulus;
    }
    return result;
}

void compare_composition(std::size_t size, std::mt19937& random) {
    const auto outer = dense(size, random);
    auto inner = dense(size, random);
    inner[0] = 0;
    const auto reference = measure("convolution Horner", size, [&] {
        return convolution_horner(outer, inner, size);
    });
    const auto current = measure("composition", size, [&] {
        return cp::compose_formal_power_series(outer, inner, size);
    });
    if (current != reference) {
        throw std::runtime_error("composition disagrees with convolution Horner");
    }
}

void check_at_scale(std::size_t size, std::mt19937& random) {
    const auto outer = dense(size, random);
    auto inner = dense(size, random);
    inner[0] = 0;

    const auto inverse = measure("reversion", size, [&] {
        return cp::revert_formal_power_series(inner, size);
    });
    const auto composed = measure("composition", size, [&] {
        return cp::compose_formal_power_series(inner, inverse, size);
    });
    Series identity(size);
    identity[1] = 1;
    if (composed != identity || cp::compose_formal_power_series(inverse, inner, size) != identity) {
        throw std::runtime_error("reversion does not compose to x");
    }

    auto square = cp::convolve_mod(outer, outer);
    square.resize(size);
    const auto root = measure("square root", size, [&] {
        return cp::sqrt_formal_power_series(square, size);
    });
    if (!root) {
        throw std::runtime_error("square root rejected a square");
    }
    auto verified_square = cp::convolve_mod(*root, *root);
    verified_square.resize(size);
    if (square != verified_square) {
        throw std::runtime_error("reported square root does not square to the input");
    }

    const auto shifted = measure("Taylor shift", size, [&] {
        return cp::polynomial_taylor_shift(outer, 18461);
    });
    if (cp::polynomial_taylor_shift(shifted, modulus - 18461) != outer) {
        throw std::runtime_error("Taylor shifts do not cancel");
    }

    const auto divisor = dense(size / 2 + 1, random);
    const auto divisions = measure("divmod", size, [&] {
        return cp::polynomial_divmod(outer, divisor);
    });
    auto recovered = cp::convolve_mod(divisions.first, divisor);
    for (std::size_t i = 0; i < divisions.second.size(); ++i) {
        recovered[i] = (recovered[i] + divisions.second[i]) % modulus;
    }
    if (recovered != outer || divisions.second.size() >= divisor.size()) {
        throw std::runtime_error("division failed reconstruction or degree bound");
    }
}

}  // namespace

int main(int argc, char** argv) {
    const auto size = argc > 1 ? std::stoul(argv[1]) : 16384;
    if (size < 2 || size > (1U << 19)) {
        throw std::invalid_argument("the scale must be between 2 and 2^19");
    }
    std::mt19937 random(34805);
    compare_composition(512, random);
    compare_composition(2048, random);
    check_at_scale(size, random);
}
