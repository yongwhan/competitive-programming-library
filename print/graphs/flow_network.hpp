// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_FLOW_NETWORK_HPP
#define CP_PRINT_FLOW_NETWORK_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace cp {
using std::min;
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

    Ints levels(int s, int target = -1) const {
        Ints d(adj.size(), -1), q{s};
        d[s] = 0;
        CP_FOR(i,q.size()) {
            int u = q[i];
            for (int id : adj[u]) {
                auto [v, cap] = edges[id];
                if (cap && d[v] < 0) {
                    d[v] = d[u] + 1;
                    // Every smaller level is already known.
                    if (v == target) return d;
                    q.push_back(v);
                }
            }
        }
        return d;
    }

    Flags residual_reachable(int s) const {
        auto d = levels(s);
        Flags reached(d.size());
        CP_FOR(i,d.size()) reached[i] = d[i] >= 0;
        return reached;
    }

    Cap send(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        Cap total = 0;
        if (s == t) return total;
        while (total < limit) {
            auto d = levels(s,t);
            if (d[t] < 0) return total;
            Ints next(adj.size()), path;
            for (int u = s;;) {
                if (u == t) {
                    Cap pushed = limit-total;
                    for (int e : path) pushed = min(pushed,edges[e].cap);
                    for (int e : path) {
                        edges[e].cap -= pushed;
                        edges[e^1].cap += pushed;
                    }
                    total += pushed;
                    if (total == limit) return total;
                    path.clear();
                    u = s;
                } else if (next[u] == int(adj[u].size())) {
                    d[u] = -1;
                    if (path.empty()) break;
                    u = edges[path.back()^1].to;
                    path.pop_back();
                } else {
                    int e = adj[u][next[u]];
                    auto [v,cap] = edges[e];
                    if (cap && d[v] == d[u]+1) {
                        path.push_back(e);
                        u = v;
                    } else ++next[u];
                }
            }
        }
        return total;
    }
};
} // namespace cp
#endif
