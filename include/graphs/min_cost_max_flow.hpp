// SPDX-License-Identifier: MIT
#ifndef CP_MIN_COST_MAX_FLOW_HPP
#define CP_MIN_COST_MAX_FLOW_HPP
#include <algorithm>
#include <cassert>
#include <cstdint>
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
        const int n = adj.size();
        vector<I> price(n);
        vector<optional<I>> dist(n);
        Ints parent(n);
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
            dist.assign(n,std::nullopt);
            dist[s] = 0;
            while (!q.empty()) {
                auto [d,u] = q.extract(q.begin()).value();
                for (int e : adj[u]) {
                    auto [v,cap,c] = arcs[e];
                    if (!cap) continue;
                    const I next = d + (c + price[u] - price[v]);
                    if (!dist[v] || next < *dist[v]) {
                        if (dist[v]) q.erase({*dist[v],v});
                        dist[v] = next;
                        q.emplace(next,v);
                        parent[v] = e;
                    }
                }
            }
            if (!dist[t]) break;
            for (int u = 0; u < n; ++u) if (dist[u]) price[u] += *dist[u];
            I sent = limit-out.flow;
            for (int v = t; v != s; v = arcs[parent[v]^1].to)
                sent = min(sent,arcs[parent[v]].cap);
            for (int v = t; v != s;) {
                int e = parent[v];
                arcs[e].cap -= sent;
                arcs[e^1].cap += sent;
                v = arcs[e^1].to;
            }
            out.flow += sent;
            out.cost += sent*(price[t]-price[s]);
        }
        return out;
    }
};
} // namespace cp
#endif
