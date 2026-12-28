// SPDX-License-Identifier: MIT
#ifndef CP_STRING_REORDERING_HPP
#define CP_STRING_REORDERING_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

namespace cp {

inline std::size_t longest_equal_run(std::string_view text) {
    char previous = 0;
    std::size_t best = 0, current = 0;
    for (const char letter : text) {
        current = letter == previous ? current + 1 : 1;
        previous = letter;
        best = std::max(best, current);
    }
    return best;
}

inline std::optional<std::string> uppercase_palindrome_reorder(std::string_view text) {
    std::array<std::size_t, 26> count{};
    for (char letter : text) ++count[letter - 'A'];
    std::string half;
    half.reserve(text.size() / 2);
    char middle = 0;
    for (std::size_t i = 0; i < count.size(); ++i) {
        const auto letter = static_cast<char>('A' + i);
        if (count[i] % 2 != 0) {
            if (middle != 0) return std::nullopt;
            middle = letter;
        }
        half.append(count[i] / 2, letter);
    }
    std::string result = half;
    if (middle != 0) result.push_back(middle);
    result.append(half.rbegin(), half.rend());
    return result;
}

// Return the least uppercase permutation with no equal adjacent letters.
inline std::optional<std::string> uppercase_adjacent_distinct_reorder(std::string_view text) {
    std::array<std::size_t, 26> count{};
    for (char letter : text) ++count[letter - 'A'];
    const auto maximum = *std::max_element(count.begin(), count.end());
    if (maximum > text.size() / 2 + text.size() % 2) return std::nullopt;
    std::string result;
    result.reserve(text.size());
    std::size_t previous = count.size();
    for (auto left = text.size(); left > 0; --left) {
        std::size_t chosen = 0;
        while (chosen == previous || count[chosen] == 0) ++chosen;
        if (left % 2 != 0) {
            // A strict majority must start this suffix, or it cannot fit later.
            const auto forced = std::find(count.begin(), count.end(), left / 2 + 1);
            if (forced != count.end()) chosen = forced - count.begin();
        }
        result.push_back(static_cast<char>('A' + chosen));
        --count[chosen];
        previous = chosen;
    }
    return result;
}

// Visit each distinct permutation in lexicographic order, including the empty string.
template<class Visit>
void for_each_distinct_string_permutation(std::string text, Visit visit) {
    const auto less = [](unsigned char a, unsigned char b) { return a < b; };
    std::sort(text.begin(), text.end(), less);
    do {
        visit(static_cast<const std::string&>(text));
    } while (std::next_permutation(text.begin(), text.end(), less));
}

}  // namespace cp
#endif
