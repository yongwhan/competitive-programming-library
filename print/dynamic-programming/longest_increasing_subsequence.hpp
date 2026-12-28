// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_LONGEST_INCREASING_SUBSEQUENCE_HPP
#define CP_PRINT_LONGEST_INCREASING_SUBSEQUENCE_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <functional>
#include <vector>

namespace cp {
using std::lower_bound;
using std::reverse;
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::vector;

template<class T, class Less = std::less<T>>
Indices longest_increasing_subsequence(const vector<T>& a, Less less = {}) {
    auto n = a.size();
    Indices prev(n), tails{n}, out;
    CP_FOR(i,n) {
        auto p = lower_bound(tails.begin()+1,tails.end(),i,
            [&](auto j, auto k) { return less(a[j],a[k]); });
        prev[i] = p[-1];
        if (p == tails.end()) tails.push_back(i);
        else *p = i;
    }
    for (auto i = tails.back(); i != n; i = prev[i]) out.push_back(i);
    reverse(CP_ALL(out));
    return out;
}
} // namespace cp
#endif
