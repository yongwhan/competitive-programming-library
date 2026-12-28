// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_ASSIGNMENT_MATCHING_HPP
#define CP_PRINT_ASSIGNMENT_MATCHING_HPP
#include "../notation.hpp"
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using Flags = std::vector<bool>;
using std::size_t;
using std::vector;

namespace detail {
template<class T>
struct AssignmentSearch {
    vector<T> price;
    Indices owner, match;
    T total{};

    explicit AssignmentSearch(size_t n) : price(n),owner(n,n) {}

    void extend(const vector<vector<T>>& a) {
        auto n = price.size(), source = match.size(), c = n;
        match.push_back(n);
        auto d = a[source];
        Indices from(n,source);
        Flags used(n);
        CP_FOR(j,n) d[j] -= price[j];
        for (;;) {
            c = n;
            CP_FOR(j,n)
                if (!used[j] && (c == n || d[j] < d[c])) c = j;
            auto r = owner[c];
            if (r == n) break;
            used[c] = true;
            // A matched edge has zero reduced cost. Eliminate its row potential.
            auto base = d[c]+price[c]-a[r][c];
            CP_FOR(j,n) if (!used[j]) {
                auto next = base+a[r][j]-price[j];
                if (next < d[j]) { d[j] = next; from[j] = r; }
            }
        }
        CP_FOR(j,n) if (used[j]) price[j] += d[j]-d[c];
        total += d[c];
        while (c != n) {
            auto r = owner[c] = from[c];
            c = std::exchange(match[r],c);
        }
    }

};
} // namespace detail

template<class T>
std::pair<T,Indices> assignment_matching(const vector<vector<T>>& a) {
    detail::AssignmentSearch<T> state(a.empty() ? 0 : a[0].size());
    CP_FOR(i,a.size()) state.extend(a);
    return {state.total,std::move(state.match)};
}
} // namespace cp
#endif
