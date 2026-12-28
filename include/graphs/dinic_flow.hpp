// SPDX-License-Identifier: MIT
#ifndef CP_DINIC_FLOW_HPP
#define CP_DINIC_FLOW_HPP
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace cp {
using std::min;
using Ints = std::vector<int>;
using std::size_t;
using std::uint64_t;
using std::vector;

struct DinicFlow {
    using Cap = uint64_t;
    struct Edge { int to; Cap cap; };
    vector<Ints> adj;
    vector<Edge> edges;

    explicit DinicFlow(int n) : adj(n) {}
    void add_arc(int u, int v, Cap cap) {
        int id = edges.size();
        adj[u].push_back(id);
        adj[v].push_back(id + 1);
        edges.push_back({v, cap});
        edges.push_back({u, 0});
    }

    Ints levels(int s, int target = -1) const {
        Ints d(adj.size(), -1), q{s};
        d[s] = 0;
        for (size_t i = 0; i < q.size(); ++i) {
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

    Cap send(int s, int t, Cap limit = UINT64_MAX) {
        Cap total = 0;
        while (s != t && total < limit) {
            auto d = levels(s,t);
            if (d[t] < 0) break;
            Ints next(adj.size()), path;
            for (int u = s;;) {
                if (u == t) {
                    Cap pushed = limit-total;
                    for (int e : path) {
                        pushed = min(pushed,edges[e].cap);
                        if (pushed == 1) break;
                    }
                    for (int e : path) {
                        edges[e].cap -= pushed;
                        edges[e^1].cap += pushed;
                    }
                    if ((total += pushed) == limit) return total;
                    path.clear();
                    u = s;
                } else if (next[u] == int(adj[u].size())) {
                    d[u] = -1;
                    if (path.empty()) break;
                    u = edges[path.back()^1].to;
                    ++next[u]; // The child has exhausted its level arcs.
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
