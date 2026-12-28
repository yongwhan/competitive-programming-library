#pragma once
// Z-function: z[i] = length of the longest common prefix of s and s[i..].
// Convention: z[0] = n. O(n).
// C++17, header-only, no I/O.
#include <algorithm>
#include <string>
#include <vector>

namespace cplib {

inline std::vector<int> z_function(const std::string& s) {
    int n = (int)s.size();
    std::vector<int> z(n, 0);
    if (n == 0) return z;
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}

}  // namespace cplib
