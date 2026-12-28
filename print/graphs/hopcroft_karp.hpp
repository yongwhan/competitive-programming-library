// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HOPCROFT_KARP_HPP
#define CP_PRINT_HOPCROFT_KARP_HPP
#include <cstddef>
#include <vector>
#include "graphs/flow_network.hpp"

namespace cp {
using AdjacencyList = std::vector<std::vector<std::size_t>>;

struct BipartiteMatching {
    std::vector<std::size_t> left_to_right, right_to_left;
    std::size_t size;
};

inline BipartiteMatching hopcroft_karp(const AdjacencyList& g, std::size_t right_count) {
    const int n = static_cast<int>(g.size()), m = static_cast<int>(right_count);
    const int s = n+m, t = s+1;
    FlowNetwork flow(t+1);
    for (int u = 0; u < n; ++u) {
        flow.add_arc(s,u,1);
        for (auto v : g[u]) flow.add_arc(u,n+static_cast<int>(v),1);
    }
    for (int v = n; v < s; ++v) flow.add_arc(v,t,1);
    BipartiteMatching out{std::vector<std::size_t>(n,m),
                          std::vector<std::size_t>(m,n),
                          static_cast<std::size_t>(flow.send(s,t))};
    for (int u = 0; u < n; ++u) for (int e : flow.adj[u]) {
        auto [v,cap] = flow.edges[e];
        if (n <= v && v < s && !cap) {
            out.left_to_right[u] = v-n;
            out.right_to_left[v-n] = u;
        }
    }
    return out;
}
} // namespace cp
#endif
