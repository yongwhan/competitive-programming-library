// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_LOWEST_COMMON_ANCESTOR_HPP
#define CP_PRINT_LOWEST_COMMON_ANCESTOR_HPP
#include <algorithm>
#include <utility>
#include <vector>
#include "data-structures/sparse_table.hpp"

namespace cp {
using Ints = std::vector<int>;
using std::minmax;
using std::pair;
using std::vector;

struct LCA {
    using P = pair<int,int>;
    Ints in;
    RMQ<P> q;

    LCA(const vector<Ints>& g, int root) : in(g.size()), q([&] {
        vector<P> s{{root,root}}, a;
        while (!s.empty()) {
            auto [v,p] = s.back();
            s.pop_back();
            in[v] = a.size();
            a.emplace_back(in[p], p);
            for (int u : g[v]) if (u != p) s.emplace_back(u,v);
        }
        return a;
    }()) {}

    int get(int a, int b) {
        auto [l,r] = minmax(in[a],in[b]);
        return l == r ? a : q.get(l+1,r+1).second;
    }
};
} // namespace cp
#endif
