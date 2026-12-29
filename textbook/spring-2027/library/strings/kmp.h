#pragma once
// Prefix function (KMP failure function) and pattern matching.
// C++17, header-only, no I/O.
#include <string>
#include <vector>

namespace cplib {

// pi[i] = length of the longest proper prefix of s[0..i] that is also a suffix.
inline std::vector<int> prefix_function(const std::string& s) {
    int n = (int)s.size();
    std::vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// Starting positions of all (possibly overlapping) occurrences of pat in text.
inline std::vector<int> kmp_find(const std::string& text, const std::string& pat) {
    std::vector<int> occ;
    if (pat.empty() || pat.size() > text.size()) return occ;
    std::vector<int> pi = prefix_function(pat);
    int j = 0;
    for (int i = 0; i < (int)text.size(); i++) {
        while (j > 0 && text[i] != pat[j]) j = pi[j - 1];
        if (text[i] == pat[j]) j++;
        if (j == (int)pat.size()) {
            occ.push_back(i - j + 1);
            j = pi[j - 1];
        }
    }
    return occ;
}

}  // namespace cplib
