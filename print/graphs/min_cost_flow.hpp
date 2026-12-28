// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_MIN_COST_FLOW_HPP
#define CP_PRINT_MIN_COST_FLOW_HPP
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>
#include "graphs/flow_network.hpp"

namespace cp {
class MinCostFlow {
public:
    using Integer = std::int64_t;
    struct Result { std::vector<Integer> flow, potential; };

private:
    using I = Integer;
    struct Edge { int u, v; I lo, hi, cost; };
    int n;
    std::vector<Edge> edges;

public:
    explicit MinCostFlow(int n) : n(n) {}
    int add_arc(int u, int v, I lo, I hi, I cost) {
        edges.push_back({u,v,lo,hi,cost});
        return static_cast<int>(edges.size()) - 1;
    }
    int add_arc(int u, int v, I cap, I cost) { return add_arc(u,v,0,cap,cost); }

    std::optional<Result> solve(std::vector<I> excess) const {
        I scale = I(n) + 1, epsilon = 1, supply = 0, demand = 0;
        FlowNetwork g(n+2);
        std::vector<I> cost, price(n), flow;
        for (auto [u,v,lo,hi,c] : edges) {
            flow.push_back(u == v && c < 0 ? hi : lo);
            I scaled = u == v || lo == hi ? 0 : c*scale;
            g.add_arc(u,v,u == v ? 0 : hi-lo);
            cost.push_back(scaled);
            epsilon = std::max({epsilon,scaled,-scaled});
            if (u != v) { excess[u] -= lo; excess[v] += lo; }
        }
        for (int u = 0; u < n; ++u) {
            if (excess[u] > 0) { g.add_arc(n,u,excess[u]); supply += excess[u]; }
            if (excess[u] < 0) { g.add_arc(u,n+1,-excess[u]); demand -= excess[u]; }
        }
        if (supply != demand || g.send(n,n+1,supply) != FlowNetwork::Cap(supply)) return {};
        // Keep the feasible flow on ordinary arcs and drop the auxiliary arcs.
        for (int u = 0; u < n; ++u) if (excess[u]) g.adj[u].pop_back();
        std::fill(excess.begin(),excess.end(),0);

        auto reduced = [&](int u, int e) {
            I c = cost[e/2];
            return (e%2 ? -c : c) + price[u] - price[g.edges[e].to];
        };
        auto push = [&](int u, int e, I amount) {
            excess[u] -= amount;
            excess[g.edges[e].to] += amount;
            g.edges[e].cap -= amount;
            g.edges[e^1].cap += amount;
        };
        do {
            epsilon -= epsilon/2;
            std::vector<int> active, next(n);
            for (int u = 0; u < n; ++u) for (int e : g.adj[u])
                if (g.edges[e].cap && reduced(u,e) < 0) push(u,e,g.edges[e].cap);
            for (int u = 0; u < n; ++u) if (excess[u] > 0) active.push_back(u);
            while (!active.empty()) {
                int u = active.back();
                active.pop_back();
                while (excess[u] > 0) {
                    auto& i = next[u];
                    if (i == static_cast<int>(g.adj[u].size())) {
                        I best = std::numeric_limits<I>::max();
                        for (int e : g.adj[u]) if (g.edges[e].cap) best = std::min(best,reduced(u,e));
                        price[u] -= best + epsilon;
                        i = 0;
                        continue;
                    }
                    int e = g.adj[u][i], v = g.edges[e].to;
                    if (!g.edges[e].cap || reduced(u,e) >= 0) { ++i; continue; }
                    I old = excess[v];
                    push(u,e,std::min(excess[u],I(g.edges[e].cap)));
                    if (old <= 0 && excess[v] > 0) active.push_back(v);
                }
            }
        } while (epsilon > 1);

        auto residue = [&](I x) { I r = x%scale; return r < 0 ? r+scale : r; };
        std::vector<bool> blocked(scale);
        for (int u = 0; u < n; ++u) for (int e : g.adj[u])
            if (g.edges[e].cap && reduced(u,e) == -1) blocked[scale-1-residue(price[u])] = true;
        I shift = std::find(blocked.begin(),blocked.end(),false)-blocked.begin();
        for (auto& p : price) p = p/scale - (p%scale < 0) + (residue(p) >= scale-shift);
        for (std::size_t i = 0; i < flow.size(); ++i) flow[i] += I(g.edges[2*i+1].cap);
        return Result{flow,price};
    }

    std::optional<Result> send_exact(int s, int t, I amount) const {
        std::vector<I> excess(n);
        excess[s] = amount;
        excess[t] = -amount;
        return solve(excess);
    }
    template<class Total>
    Total total_cost(const Result& result) const {
        Total total{};
        for (std::size_t i = 0; i < edges.size(); ++i) total += Total(result.flow[i])*edges[i].cost;
        return total;
    }
};
} // namespace cp
#endif
