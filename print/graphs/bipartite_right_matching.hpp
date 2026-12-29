// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_BIPARTITE_RIGHT_MATCHING_HPP
#define CP_PRINT_BIPARTITE_RIGHT_MATCHING_HPP
#include "../notation.hpp"
#include <cstddef>
#include <utility>
#include <vector>
#include "graphs/dinic_flow.hpp"

namespace cp {
using AdjacencyList = std::vector<std::vector<std::size_t>>;
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::pair;

inline pair<size_t,Indices>
bipartite_right_matching(const AdjacencyList& g, int m) {
    int n = g.size(), s = n+m, t = s+1;
    DinicFlow flow(t+1);
    REP(v,m) flow.add_arc(n+v,t,1);
    REP(u,n) {
        flow.add_arc(s,u,1);
        for (auto v : g[u]) flow.add_arc(u,n+v,1);
    }
    auto count = flow.send(s,t);
    Indices right(m,n);
    REP(u,n) for (int e : flow.adj[u]) {
        auto [v,cap] = flow.edges[e];
        if (v != s && !cap) right[v-n] = u;
    }
    return {count,std::move(right)};
}
} // namespace cp
#endif
