// SPDX-License-Identifier: MIT
#ifndef CP_MIN_COST_MAX_FLOW_HPP
#define CP_MIN_COST_MAX_FLOW_HPP
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <utility>
#include <vector>

namespace cp {
using Ints = std::vector<int>;
using std::min;
using std::optional;
using std::pair;
using std::vector;
class MinCostMaxFlow {
    using I = std::int64_t;
    struct Arc { int to; I cap, cost; };
    vector<Ints> adj;
    vector<Arc> arcs;

public:
    struct Result { I flow, cost; };

    explicit MinCostMaxFlow(int n) : adj(n) {}
    void add_arc(int u, int v, I cap, I cost) {
        adj[u].push_back(arcs.size());
        arcs.push_back({v,cap,cost});
        adj[v].push_back(arcs.size());
        arcs.push_back({u,0,-cost});
    }

    // Sends up to limit through the current residual network. An empty result
    // means the input has a negative-cost residual cycle.
    optional<Result> send(int s, int t, I limit) {
        assert(s != t && limit >= 0);
        const auto inf = std::numeric_limits<I>::max();
        const int n = adj.size();
        vector<I> price(n), dist(n);
        Ints parent(n), path;
        for (int pass = n;;) {
            bool changed = false;
            for (int u = 0; u < n; ++u) for (int e : adj[u]) {
                auto [v,cap,c] = arcs[e];
                if (cap && price[u]+c < price[v]) {
                    price[v] = price[u]+c;
                    changed = true;
                }
            }
            if (!changed) break;
            if (!--pass) return {};
        }
        Result out{};
        while (out.flow < limit) {
            std::set<pair<I,int>> q{{0,s}};
            dist.assign(n,inf);
            dist[s] = 0;
            while (!q.empty()) {
                auto [d,u] = q.extract(q.begin()).value();
                for (int e : adj[u]) {
                    auto [v,cap,c] = arcs[e];
                    if (!cap) continue;
                    I next = d + (c + price[u] - price[v]);
                    if (next < dist[v]) {
                        q.erase({dist[v],v});
                        q.emplace(next,v);
                        dist[v] = next;
                        parent[v] = e;
                    }
                }
            }
            if (dist[t] == inf) break;
            for (int u = 0; u < n; ++u) if (dist[u] != inf) price[u] += dist[u];
            I sent = limit-out.flow;
            path.clear();
            for (int v = t; v != s;) {
                int e = parent[v];
                path.push_back(e);
                sent = min(sent,arcs[e].cap);
                v = arcs[e^1].to;
            }
            for (int e : path) {
                arcs[e].cap -= sent;
                arcs[e^1].cap += sent;
            }
            out.flow += sent;
            out.cost += sent*(price[t]-price[s]);
        }
        return out;
    }
};
} // namespace cp
#endif
