#pragma once
#include "kmp.h"
#include <algorithm>
#include <string>

namespace cplib {

// Append only the part of word beyond its longest overlap with result.
// word is independent of result, and its size fits in int.
inline void append_with_overlap(std::string& result, const std::string& word) {
    if (word.empty()) return;
    auto pi = prefix_function(word);
    std::size_t start = result.size() - std::min(result.size(), word.size());
    std::size_t matched = 0;
    for (std::size_t i = start; i < result.size(); ++i) {
        while (matched > 0 && result[i] != word[matched])
            matched = pi[matched - 1];
        if (result[i] == word[matched]) ++matched;
    }
    result.append(word, matched, std::string::npos);
}

}  // namespace cplib
