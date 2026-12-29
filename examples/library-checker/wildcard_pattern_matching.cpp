// SPDX-License-Identifier: MIT
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "numerical-algorithms/modular_convolution.hpp"

namespace {
std::array<std::vector<std::uint32_t>, 3> letter_powers(const std::string& word) {
    std::array<std::vector<std::uint32_t>, 3> powers;
    for (auto& coefficients : powers) coefficients.reserve(word.size());
    for (const auto ch : word) {
        const auto code = ch == '*' ? 0U : static_cast<std::uint32_t>(ch - 'a' + 1);
        powers[0].push_back(code);
        powers[1].push_back(code * code);
        powers[2].push_back(code * code * code);
    }
    return powers;
}
}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string text, pattern;
    if (!(std::cin >> text >> pattern)) return 0;
    std::reverse(pattern.begin(), pattern.end());
    const auto a = letter_powers(text);
    const auto b = letter_powers(pattern);
    const auto left = cp::convolve_bounded_nonnegative(a[2], b[0]);
    const auto middle = cp::convolve_bounded_nonnegative(a[1], b[1]);
    const auto right = cp::convolve_bounded_nonnegative(a[0], b[2]);

    // Sum x*y*(x-y)^2 at each alignment. Wildcards have code zero.
    std::string matches;
    matches.reserve(text.size() - pattern.size() + 1);
    for (std::size_t end = pattern.size() - 1; end < text.size(); ++end) {
        matches.push_back(left[end] + right[end] == 2 * middle[end] ? '1' : '0');
    }
    std::cout << matches << '\n';
}
