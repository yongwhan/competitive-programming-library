// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_DINIC_FLOW_HPP
#define CP_PRINT_DINIC_FLOW_HPP
#include "../notation.hpp"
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
        adj[u].push_back(edges.size());
        edges.push_back({v,cap});
        adj[v].push_back(edges.size());
        edges.push_back({u,0});
    }

    Ints levels(int s, int target = -1) const {
        Ints d(adj.size(),-1), q{s};
        d[s] = 0;
        REP(i,q.size()) for (int e : adj[q[i]]) {
            auto [v,cap] = edges[e];
            if (cap && d[v] < 0) {
                d[v] = d[q[i]]+1;
                if (v == target) return d;
                q.push_back(v);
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
            for (int u = s; total < limit;) {
                if (u == t) {
                    Cap pushed = limit-total;
                    for (int e : path) pushed = min(pushed,edges[e].cap);
                    for (int e : path) {
                        edges[e].cap -= pushed;
                        edges[e^1].cap += pushed;
                    }
                    total += pushed;
                    path.clear();
                    u = s;
                } else if (auto& i = next[u]; i == int(adj[u].size())) {
                    if (u == s) break;
                    d[u] = -1;
                    u = edges[path.back()^1].to;
                    path.pop_back();
                } else {
                    int e = adj[u][i];
                    auto [v,cap] = edges[e];
                    if (cap && d[v] == d[u]+1) {
                        path.push_back(e);
                        u = v;
                    } else ++i;
                }
            }
        }
        return total;
    }
};
} // namespace cp
#endif
