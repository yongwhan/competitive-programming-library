// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_MIN_COST_FLOW_HPP
#define CP_PRINT_MIN_COST_FLOW_HPP
#include <algorithm>
#include <cstddef>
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
    using V = std::size_t;
    struct Edge { V u, v; I lower, upper, cost; };
    struct Arc { V to; I cap, cost; };
    V n;
    std::vector<Edge> edges;

public:
    explicit MinCostFlow(V vertices) : n(vertices) {}
    V add_arc(V u, V v, I lo, I hi, I cost) {
        edges.push_back({u, v, lo, hi, cost});
        return edges.size()-1;
    }
    V add_arc(V u, V v, I cap, I cost) { return add_arc(u,v,0,cap,cost); }

    std::optional<Result> solve(std::vector<I> excess) const {
        I scale = static_cast<I>(n)+1, epsilon = 1;
        const V absent = std::numeric_limits<V>::max();
        std::vector<std::vector<V>> adj(n);
        std::vector<Arc> arcs;
        std::vector<V> forward(edges.size(), absent);
        std::vector<I> price(n), flow(edges.size());
        FlowNetwork feasible(n+2);
        for (V i = 0; i < edges.size(); ++i) {
            auto [u,v,lo,hi,cost] = edges[i];
            flow[i] = u == v && cost < 0 ? hi : lo;
            if (u == v) continue;
            excess[u] -= lo;
            excess[v] += lo;
            if (hi == lo) continue;
            forward[i] = arcs.size();
            adj[u].push_back(arcs.size());
            arcs.push_back({v,hi-lo,cost*scale});
            adj[v].push_back(arcs.size());
            arcs.push_back({u,0,-cost*scale});
            feasible.add_arc(u,v,hi-lo);
            epsilon = std::max(epsilon, std::max(cost,-cost)*scale);
        }
        I demand = 0, supply = 0;
        for (V u = 0; u < n; ++u) {
            if (excess[u] > 0) { feasible.add_arc(n,u,excess[u]); supply += excess[u]; }
            if (excess[u] < 0) { feasible.add_arc(u,n+1,-excess[u]); demand -= excess[u]; }
        }
        if (demand != supply || feasible.send(n,n+1,supply) != static_cast<std::uint64_t>(supply)) {
            return std::nullopt;
        }

        auto reduced = [&](V u, V e) { return arcs[e].cost + price[u] - price[arcs[e].to]; };
        auto push = [&](V u, V e, I amount) {
            excess[u] -= amount;
            excess[arcs[e].to] += amount;
            arcs[e].cap -= amount;
            arcs[e^1].cap += amount;
        };
        do {
            epsilon = epsilon/2 + epsilon%2;
            std::vector<V> active, next(n);
            for (V u = 0; u < n; ++u) for (V e : adj[u]) {
                if (arcs[e].cap && reduced(u,e) < 0) push(u,e,arcs[e].cap);
            }
            for (V u = 0; u < n; ++u) if (excess[u] > 0) active.push_back(u);
            while (!active.empty()) {
                V u = active.back();
                active.pop_back();
                while (excess[u] > 0) {
                    auto& i = next[u];
                    if (i == adj[u].size()) {
                        I best = std::numeric_limits<I>::max();
                        for (V e : adj[u]) if (arcs[e].cap) best = std::min(best,reduced(u,e));
                        price[u] -= best + epsilon;
                        i = 0;
                        continue;
                    }
                    V e = adj[u][i], v = arcs[e].to;
                    if (!arcs[e].cap || reduced(u,e) >= 0) { ++i; continue; }
                    I previous = excess[v];
                    push(u,e,std::min(excess[u],arcs[e].cap));
                    if (previous <= 0 && excess[v] > 0) active.push_back(v);
                }
            }
        } while (epsilon > 1);

        auto residue = [&](I p) { I r = p % scale; return r < 0 ? r+scale : r; };
        // Choose a rounding shift that preserves every residual dual inequality.
        std::vector<bool> forbidden(scale);
        for (V u = 0; u < n; ++u) for (V e : adj[u]) {
            if (arcs[e].cap && reduced(u,e) == -1) forbidden[scale-1-residue(price[u])] = true;
        }
        I shift = std::find(forbidden.begin(),forbidden.end(),false)-forbidden.begin();
        for (auto& p : price) p = p/scale - (p%scale < 0) + (residue(p) >= scale-shift);
        for (V i = 0; i < edges.size(); ++i) {
            if (forward[i] != absent) flow[i] += arcs[forward[i]^1].cap;
        }
        return Result{flow,price};
    }

    std::optional<Result> send_exact(V source, V sink, I amount) const {
        std::vector<I> supply(n);
        supply[source] = amount;
        supply[sink] = -amount;
        return solve(supply);
    }
    template<class Total>
    Total total_cost(const Result& result) const {
        Total cost{};
        for (V i = 0; i < edges.size(); ++i) cost += Total(result.flow[i])*edges[i].cost;
        return cost;
    }
};
} // namespace cp
#endif
