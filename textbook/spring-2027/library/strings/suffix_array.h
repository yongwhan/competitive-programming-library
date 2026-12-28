#pragma once
// Suffix array in O(n log n) via cyclic-shift doubling with counting sort,
// plus Kasai's LCP array. Input must not contain the '\0' character.
// C++17, header-only, no I/O.
#include <algorithm>
#include <string>
#include <utility>
#include <vector>

namespace cplib {

// sa[i] = starting index of the i-th smallest suffix.
inline std::vector<int> suffix_array(const std::string& str) {
    std::string s = str;
    s += '\0';  // sentinel smaller than any allowed character
    int n = (int)s.size();
    std::vector<int> p(n), c(n), pn(n), cn(n), cnt(std::max(256, n), 0);
    for (int i = 0; i < n; i++) cnt[(unsigned char)s[i]]++;
    for (int i = 1; i < (int)cnt.size(); i++) cnt[i] += cnt[i - 1];
    for (int i = 0; i < n; i++) p[--cnt[(unsigned char)s[i]]] = i;
    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; i++) {
        if (s[p[i]] != s[p[i - 1]]) classes++;
        c[p[i]] = classes - 1;
    }
    for (int h = 0; (1 << h) < n && classes < n; h++) {
        for (int i = 0; i < n; i++) {
            pn[i] = p[i] - (1 << h);
            if (pn[i] < 0) pn[i] += n;
        }
        std::fill(cnt.begin(), cnt.begin() + classes, 0);
        for (int i = 0; i < n; i++) cnt[c[pn[i]]]++;
        for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) p[--cnt[c[pn[i]]]] = pn[i];
        cn[p[0]] = 0;
        classes = 1;
        for (int i = 1; i < n; i++) {
            std::pair<int, int> cur = {c[p[i]], c[(p[i] + (1 << h)) % n]};
            std::pair<int, int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << h)) % n]};
            if (cur != prev) classes++;
            cn[p[i]] = classes - 1;
        }
        c.swap(cn);
    }
    return std::vector<int>(p.begin() + 1, p.end());
}

// Kasai: lcp[i] = LCP(suffix sa[i], suffix sa[i+1]); size n-1 (0 if n <= 1).
inline std::vector<int> lcp_array(const std::string& s, const std::vector<int>& sa) {
    int n = (int)s.size();
    std::vector<int> rank(n), lcp(n > 0 ? n - 1 : 0, 0);
    for (int i = 0; i < n; i++) rank[sa[i]] = i;
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (rank[i] == n - 1) { k = 0; continue; }
        int j = sa[rank[i] + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
        lcp[rank[i]] = k;
        if (k > 0) k--;
    }
    return lcp;
}

}  // namespace cplib
