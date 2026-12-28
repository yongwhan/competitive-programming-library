// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_FLOW_NETWORK_HPP
#define CP_PRINT_FLOW_NETWORK_HPP
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace cp {
using std::size_t;
using std::uint64_t;
using std::vector;

struct FlowNetwork {
    using Cap = uint64_t;
    struct Edge { int to; Cap cap; };
    vector<vector<int>> adj;
    vector<Edge> edges;

    explicit FlowNetwork(int n) : adj(n) {}
    void add_arc(int u, int v, Cap cap) {
        int id = static_cast<int>(edges.size());
        adj[u].push_back(id);
        adj[v].push_back(id + 1);
        edges.push_back({v, cap});
        edges.push_back({u, 0});
    }

    vector<int> levels(int s) const {
        vector<int> d(adj.size(), -1), q{s};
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

    vector<bool> residual_reachable(int s) const {
        auto d = levels(s);
        vector<bool> reached(d.size());
        for (size_t i = 0; i < d.size(); ++i) reached[i] = d[i] >= 0;
        return reached;
    }

    Cap send(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        Cap total = 0;
        if (s == t) return total;
        while (total < limit) {
            auto d = levels(s);
            if (d[t] < 0) return total;
            vector<size_t> next(adj.size());
            vector<int> path;
            int u = s;
            while (total < limit) {
                if (u == t) {
                    Cap pushed = limit-total;
                    for (int e : path) pushed = std::min(pushed,edges[e].cap);
                    for (int e : path) {
                        edges[e].cap -= pushed;
                        edges[e^1].cap += pushed;
                    }
                    total += pushed;
                    path.clear();
                    u = s;
                    continue;
                }
                auto& i = next[u];
                while (i < adj[u].size()) {
                    auto [v,cap] = edges[adj[u][i]];
                    if (cap && d[v] == d[u]+1) break;
                    ++i;
                }
                if (i < adj[u].size()) {
                    path.push_back(adj[u][i]);
                    u = edges[path.back()].to;
                } else {
                    d[u] = -1;
                    if (path.empty()) break;
                    u = edges[path.back()^1].to;
                    path.pop_back();
                }
            }
        }
        return total;
    }
};
} // namespace cp
#endif
