#pragma once
#include "../math/ntt.h"
#include <algorithm>
#include <string>
#include <vector>

namespace cplib {

// ATGC alphabet, nonempty pattern, 0 <= radius <= 200000.
// Text and pattern lengths are each at most 200000.
inline std::vector<int> fuzzy_matches(const std::string& text,
                                      const std::string& pattern, int radius) {
    int n = (int)text.size(), m = (int)pattern.size();
    if (m == 0 || m > n) return {};
    std::vector<int> score(n - m + 1);
    for (char letter : std::string("ATGC")) {
        if (pattern.find(letter) == std::string::npos) continue;
        std::vector<int> difference(n + 1);
        for (int q = 0; q < n; ++q)
            if (text[q] == letter) {
                ++difference[std::max(0, q - radius)];
                --difference[std::min(n, q + radius + 1)];
            }
        std::vector<long long> available(n), reversed(m);
        int active = 0;
        for (int p = 0; p < n; ++p) {
            active += difference[p];
            available[p] = active > 0;
        }
        for (int j = 0; j < m; ++j) reversed[m - 1 - j] = pattern[j] == letter;
        auto product = ntt_multiply(available, reversed);
        for (int i = 0; i <= n - m; ++i)
            score[i] += (int)product[i + m - 1];
    }
    std::vector<int> starts;
    for (int i = 0; i <= n - m; ++i)
        if (score[i] == m) starts.push_back(i);
    return starts;
}

}  // namespace cplib
