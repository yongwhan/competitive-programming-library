#pragma once
// Manacher's algorithm, O(n).
// d1[i]: number of odd palindromes centered at i (radius incl. center);
//        longest odd palindrome centered at i has length 2*d1[i] - 1.
// d2[i]: number of even palindromes with center between i-1 and i;
//        longest such palindrome has length 2*d2[i].
// C++17, header-only, no I/O.
#include <algorithm>
#include <string>
#include <utility>
#include <vector>

namespace cplib {

inline std::pair<std::vector<int>, std::vector<int>> manacher(const std::string& s) {
    int n = (int)s.size();
    std::vector<int> d1(n, 0), d2(n, 0);
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 1 : std::min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
        d1[i] = k--;
        if (i + k > r) { l = i - k; r = i + k; }
    }
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = (i > r) ? 0 : std::min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
        d2[i] = k--;
        if (i + k > r) { l = i - k - 1; r = i + k; }
    }
    return {d1, d2};
}

}  // namespace cplib
