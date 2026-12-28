#pragma once
#include <vector>

namespace cplib {
// g[m] for a pile split into at least two consecutive positive sizes.
inline std::vector<int> consecutive_split_grundy(int n) {
    std::vector<int> g(n + 1), px(n + 2);
    int maxParts = 1;
    while (1LL * (maxParts + 1) * (maxParts + 2) / 2 <= n) ++maxParts;
    std::vector<int> seen(maxParts + 1);
    for (int m = 1; m <= n; ++m) {
        for (int k = 2; 1LL * k * (k + 1) / 2 <= m; ++k) {
            int rest = (int)(m - 1LL * k * (k - 1) / 2);
            if (rest % k != 0) continue;
            int first = rest / k;
            int value = px[first + k] ^ px[first];
            if (value <= maxParts) seen[value] = m;
        }
        while (seen[g[m]] == m) ++g[m];
        px[m + 1] = px[m] ^ g[m];
    }
    return g;
}

inline int minimum_consecutive_winning_split(int n) {
    auto g = consecutive_split_grundy(n);
    for (int k = 2; 1LL * k * (k + 1) / 2 <= n; ++k) {
        int rest = (int)(n - 1LL * k * (k - 1) / 2);
        if (rest % k != 0) continue;
        int value = 0, first = rest / k;
        for (int i = first; i < first + k; ++i) value ^= g[i];
        if (value == 0) return k;
    }
    return -1;
}
}  // namespace cplib
