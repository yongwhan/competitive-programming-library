// SPDX-License-Identifier: MIT
#ifndef CP_BALANCED_SUBSTRINGS_HPP
#define CP_BALANCED_SUBSTRINGS_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace cp {

// Shortest non-subsequence over a nonempty alphabet of distinct byte values.
inline std::string shortest_missing_subsequence(std::string_view text, std::string_view alphabet) {
    assert(!alphabet.empty());
    std::array<int, 256> ids;
    ids.fill(-1);
    for (std::size_t i = 0; i < alphabet.size(); ++i) ids[static_cast<unsigned char>(alphabet[i])] = i;
    std::vector<bool> seen(alphabet.size());
    std::size_t remaining = alphabet.size();
    std::string result;
    for (unsigned char ch : text) {
        const auto id = ids[ch];
        if (id < 0 || seen[id]) continue;
        seen[id] = true;
        if (--remaining == 0) {
            result.push_back(static_cast<char>(ch));
            std::fill(seen.begin(), seen.end(), false);
            remaining = alphabet.size();
        }
    }
    for (std::size_t i = 0; i < alphabet.size(); ++i) {
        if (!seen[i]) {
            result.push_back(alphabet[i]);
            break;
        }
    }
    return result;
}

// Count nonempty substrings with equal counts of every letter present in text.
inline std::uint64_t balanced_alphabet_substring_count(std::string_view text) {
    if (text.empty()) return 0;
    std::array<int, 26> mapping;
    mapping.fill(-1);
    int size = 0;
    for (auto ch : text) if (mapping[ch - 'a'] == -1) mapping[ch - 'a'] = size++;
    if (size == 1) return std::uint64_t{text.size()} * (text.size() + 1) / 2;
    std::vector<std::array<int, 25>> states(text.size() + 1);
    std::array<int, 26> counts{};
    for (std::size_t i = 0; i < text.size(); ++i) {
        ++counts[mapping[text[i] - 'a']];
        for (int k = 1; k < size; ++k) states[i + 1][k - 1] = counts[k] - counts[0];
    }
    std::sort(states.begin(), states.end());
    std::uint64_t result = 0, run = 0;
    for (std::size_t i = 0; i < states.size(); ++i) {
        if (i == 0 || states[i] != states[i - 1]) run = 0;
        result += run++;
    }
    return result;
}

}  // namespace cp
#endif
