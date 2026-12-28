#pragma once
#include <algorithm>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

// Min-cost max-flow via successive shortest augmenting paths, with SPFA
// (queue-based Bellman-Ford) for the shortest-path step, so negative edge
// costs are allowed as long as the graph has no negative cycle.
// Returns the maximum flow and, among all maximum flows, the minimum cost.
// Complexity O(F * V * E) worst case; fast in practice on contest sizes.
struct MCMF {
    struct Edge {
        int to;
        long long cap, cost;
    };

    int n;
    std::vector<Edge> es;
    std::vector<std::vector<int>> g;

    explicit MCMF(int n_) : n(n_), g(n_) {}

    // Returns the id of the forward edge.
    int addEdge(int u, int v, long long cap, long long cost) {
        int id = (int)es.size();
        g[u].push_back(id);
        es.push_back({v, cap, cost});
        g[v].push_back(id + 1);
        es.push_back({u, 0, -cost});
        return id;
    }

    // {max flow, min cost of a max flow}
    std::pair<long long, long long> minCostMaxFlow(int s, int t) {
        const long long INF = std::numeric_limits<long long>::max() / 4;
        long long flow = 0, cost = 0;
        while (true) {
            std::vector<long long> dist(n, INF);
            std::vector<int> pe(n, -1);
            std::vector<char> inq(n, 0);
            std::queue<int> q;
            dist[s] = 0;
            q.push(s);
            inq[s] = 1;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                inq[u] = 0;
                for (int id : g[u]) {
                    const Edge& e = es[id];
                    if (e.cap > 0 && dist[u] + e.cost < dist[e.to]) {
                        dist[e.to] = dist[u] + e.cost;
                        pe[e.to] = id;
                        if (!inq[e.to]) {
                            inq[e.to] = 1;
                            q.push(e.to);
                        }
                    }
                }
            }
            if (dist[t] >= INF) break;
            long long push = INF;
            for (int v = t; v != s; v = es[pe[v] ^ 1].to) push = std::min(push, es[pe[v]].cap);
            for (int v = t; v != s; v = es[pe[v] ^ 1].to) {
                es[pe[v]].cap -= push;
                es[pe[v] ^ 1].cap += push;
            }
            flow += push;
            cost += push * dist[t];
        }
        return {flow, cost};
    }
};
