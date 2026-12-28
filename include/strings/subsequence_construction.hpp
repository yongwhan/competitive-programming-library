// SPDX-License-Identifier: MIT
#ifndef CP_SUBSEQUENCE_CONSTRUCTION_HPP
#define CP_SUBSEQUENCE_CONSTRUCTION_HPP

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

namespace cp {

// Shortest binary word with exactly count distinct nonempty subsequences.
inline std::string shortest_binary_subsequence_count_word(unsigned count) {
    if (count == 0) return {};
    const auto sum = count + 2;
    unsigned best = count, first = 1;
    for (unsigned candidate = 2; candidate <= sum / 2; ++candidate) {
        unsigned a = sum - candidate, b = candidate, steps = 0;
        while (b > 1 && steps < best) {
            steps += a / b;
            const auto remainder = a % b;
            a = b;
            b = remainder;
        }
        if (b == 1 && steps + a - 1 < best) {
            best = steps + a - 1;
            first = candidate;
        }
    }
    auto zeros = first, ones = sum - first;
    std::string word;
    word.reserve(best);
    while (zeros != ones) {
        if (zeros > ones) {
            zeros -= ones;
            word.push_back('0');
        } else {
            ones -= zeros;
            word.push_back('1');
        }
    }
    std::reverse(word.begin(), word.end());
    return word;
}

}  // namespace cp
#endif
