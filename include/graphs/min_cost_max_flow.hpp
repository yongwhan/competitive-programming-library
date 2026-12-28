// SPDX-License-Identifier: MIT
#ifndef CP_MIN_COST_MAX_FLOW_HPP
#define CP_MIN_COST_MAX_FLOW_HPP
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

namespace cp {
class MinCostMaxFlow {
    using I = std::int64_t;
    struct Arc { int to; I cap, cost; };
    std::vector<std::vector<int>> adj;
    std::vector<Arc> arcs;

public:
    struct Result { I flow, cost; };

    explicit MinCostMaxFlow(int n) : adj(n) {}
    void add_arc(int u, int v, I cap, I cost) {
        int id = static_cast<int>(arcs.size());
        adj[u].push_back(id);
        adj[v].push_back(id+1);
        arcs.push_back({v,cap,cost});
        arcs.push_back({u,0,-cost});
    }

    // Sends up to limit through the current residual network. An empty result
    // means the input has a negative-cost residual cycle.
    std::optional<Result> send(int s, int t, I limit) {
        assert(s != t && limit >= 0);
        const auto inf = std::numeric_limits<I>::max();
        const int n = static_cast<int>(adj.size());
        std::vector<I> price(n), dist(n);
        std::vector<int> parent(n);
        for (int pass = 0; pass < n; ++pass) {
            bool changed = false;
            for (int u = 0; u < n; ++u) for (int e : adj[u]) {
                auto [v,cap,c] = arcs[e];
                if (cap && price[u]+c < price[v]) {
                    price[v] = price[u]+c;
                    changed = true;
                }
            }
            if (!changed) break;
            if (pass == n-1) return {};
        }
        Result out{0,0};
        while (out.flow < limit) {
            using Step = std::pair<I,int>;
            std::priority_queue<Step,std::vector<Step>,std::greater<Step>> q;
            std::fill(dist.begin(),dist.end(),inf);
            dist[s] = 0;
            q.emplace(0,s);
            while (!q.empty()) {
                auto [d,u] = q.top();
                q.pop();
                if (d != dist[u]) continue;
                for (int e : adj[u]) {
                    auto [v,cap,c] = arcs[e];
                    if (!cap) continue;
                    I next = d + (c + price[u] - price[v]);
                    if (next < dist[v]) {
                        dist[v] = next;
                        parent[v] = e;
                        q.emplace(next,v);
                    }
                }
            }
            if (dist[t] == inf) break;
            for (int u = 0; u < n; ++u) if (dist[u] != inf) price[u] += dist[u];
            I sent = limit-out.flow;
            for (int v = t; v != s; v = arcs[parent[v]^1].to)
                sent = std::min(sent,arcs[parent[v]].cap);
            for (int v = t; v != s; v = arcs[parent[v]^1].to) {
                int e = parent[v];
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
