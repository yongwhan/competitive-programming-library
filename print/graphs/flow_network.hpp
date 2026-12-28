// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_FLOW_NETWORK_HPP
#define CP_PRINT_FLOW_NETWORK_HPP
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace cp {
using Ints = std::vector<int>;
using Flags = std::vector<bool>;
using std::size_t;
using std::uint64_t;
using std::vector;

struct FlowNetwork {
    using Cap = uint64_t;
    struct Edge { int to; Cap cap; };
    vector<Ints> adj;
    vector<Edge> edges;

    explicit FlowNetwork(int n) : adj(n) {}
    void add_arc(int u, int v, Cap cap) {
        int id = static_cast<int>(edges.size());
        adj[u].push_back(id);
        adj[v].push_back(id + 1);
        edges.push_back({v, cap});
        edges.push_back({u, 0});
    }

    Ints levels(int s) const {
        Ints d(adj.size(), -1), q{s};
        d[s] = 0;
        for (size_t i = 0; i < q.size(); ++i) {
            int u = q[i];
            for (int id : adj[u]) {
                auto [v, cap] = edges[id];
                if (cap && d[v] < 0) {
                    d[v] = d[u] + 1;
                    q.push_back(v);
                }
            }
        }
        return d;
    }

    Flags residual_reachable(int s) const {
        auto d = levels(s);
        Flags reached(d.size());
        for (size_t i = 0; i < d.size(); ++i) reached[i] = d[i] >= 0;
        return reached;
    }

    Cap send(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        Cap total = 0;
        if (s == t) return total;
        while (total < limit) {
            auto d = levels(s);
            if (d[t] < 0) return total;
            Ints next(adj.size()), path{s};
            while (!path.empty() && total < limit) {
                int u = path.back();
                if (u == t) {
                    path.pop_back();
                    Cap pushed = limit - total;
                    for (int v : path) pushed = std::min(pushed, edges[adj[v][next[v]]].cap);
                    for (int v : path) {
                        int id = adj[v][next[v]];
                        edges[id].cap -= pushed;
                        edges[id ^ 1].cap += pushed;
                    }
                    total += pushed;
                    path.resize(1);
                    continue;
                }
                auto& i = next[u];
                while (i < static_cast<int>(adj[u].size())) {
                    auto [v, cap] = edges[adj[u][i]];
                    if (cap && d[v] == d[u] + 1) break;
                    ++i;
                }
                if (i == static_cast<int>(adj[u].size())) {
                    d[u] = -1;
                    path.pop_back();
                } else path.push_back(edges[adj[u][i]].to);
            }
        }
        return total;
    }
};
} // namespace cp
#endif
