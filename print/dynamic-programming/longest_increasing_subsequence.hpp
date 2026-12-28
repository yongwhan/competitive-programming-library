// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_LONGEST_INCREASING_SUBSEQUENCE_HPP
#define CP_PRINT_LONGEST_INCREASING_SUBSEQUENCE_HPP
#include <algorithm>
#include <cstddef>
#include <functional>
#include <vector>

namespace cp {
template<class T, class Less = std::less<T>>
std::vector<std::size_t> longest_increasing_subsequence(const std::vector<T>& a, Less less = {}) {
    auto n = a.size();
    std::vector<std::size_t> prev(n), tails{n}, out;
    for (std::size_t i = 0; i < n; ++i) {
        auto p = std::lower_bound(tails.begin()+1,tails.end(),a[i],
            [&](std::size_t j, const T& x) { return less(a[j],x); });
        prev[i] = p[-1];
        if (p == tails.end()) tails.push_back(i);
        else *p = i;
    }
    for (auto i = tails.back(); i != n; i = prev[i]) out.push_back(i);
    std::reverse(out.begin(),out.end());
    return out;
}
} // namespace cp
#endif
