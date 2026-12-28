// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HOPCROFT_KARP_HPP
#define CP_PRINT_HOPCROFT_KARP_HPP
#include <cstddef>
#include <vector>
#include "graphs/flow_network.hpp"

namespace cp {
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::vector;

using AdjacencyList = vector<Indices>;

struct BipartiteMatching {
    Indices left_to_right, right_to_left;
    size_t size;
};

inline BipartiteMatching hopcroft_karp(const AdjacencyList& g, size_t right_count) {
    const int n = g.size(), m = right_count;
    const int s = n+m, t = s+1;
    FlowNetwork flow(t+1);
    for (int u = 0; u < n; ++u) {
        flow.add_arc(s,u,1);
        for (auto v : g[u]) flow.add_arc(u,n+v,1);
    }
    for (int v = n; v < s; ++v) flow.add_arc(v,t,1);
    BipartiteMatching out{Indices(n,m),
                          Indices(m,n),
                          static_cast<size_t>(flow.send(s,t))};
    for (int u = 0; u < n; ++u) for (int e : flow.adj[u]) {
        auto [v,cap] = flow.edges[e];
        // Even arcs leaving the left side are the original unit edges.
        if (e%2 == 0 && !cap) {
            out.left_to_right[u] = v-n;
            out.right_to_left[v-n] = u;
        }
    }
    return out;
}
} // namespace cp
#endif
