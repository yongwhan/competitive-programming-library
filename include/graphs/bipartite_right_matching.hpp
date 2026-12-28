// SPDX-License-Identifier: MIT
#ifndef CP_BIPARTITE_RIGHT_MATCHING_HPP
#define CP_BIPARTITE_RIGHT_MATCHING_HPP
#include <cstddef>
#include <utility>
#include <vector>
#include "graphs/dinic_flow.hpp"

namespace cp {
using AdjacencyList = std::vector<std::vector<std::size_t>>;
using Indices = std::vector<std::size_t>;
using std::pair;
using std::size_t;

// Return the cardinality and the left mate of each right vertex.
inline pair<size_t,Indices> bipartite_right_matching(const AdjacencyList& g, int m) {
    int n = g.size(), s = n+m, t = s+1;
    DinicFlow flow(t+1);
    for (int u = 0; u < n; ++u) if (!g[u].empty()) {
        flow.add_arc(s,u,1);
        for (auto v : g[u]) {
            v += n;
            // An isolated right vertex does not need a sink arc.
            if (flow.adj[v].empty()) flow.add_arc(v,t,1);
            flow.add_arc(u,v,1);
        }
    }
    auto count = size_t(flow.send(s,t));
    Indices mate(m,n);
    for (int v = n; v < s; ++v) for (int e : flow.adj[v]) {
        auto [u,cap] = flow.edges[e];
        if (u < n && cap) mate[v-n] = u;
    }
    return {count,std::move(mate)};
}
} // namespace cp
#endif
