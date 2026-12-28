#pragma once
#include <algorithm>
#include <limits>
#include <queue>
#include <vector>

// Dinic's maximum flow. O(V^2 E) in general, O(E sqrt(E)) for unit
// capacities, O(E sqrt(V)) for unit networks (e.g. bipartite matching).
// Bounds assume isolated vertices are removed. Requires distinct terminals,
// nonnegative capacities, and a maximum flow that fits in long long.
// Directed edges; add both directions for
// undirected. After maxflow(), the flow on edge id is its original capacity
// minus es[id].cap, and es[id ^ 1] is the reverse edge.
struct Dinic {
    struct Edge {
        int to;
        long long cap;
    };

    int n;
    std::vector<Edge> es;
    std::vector<std::vector<int>> g;
    std::vector<int> level, it;

    explicit Dinic(int n_) : n(n_), g(n_) {}

    // Returns the id of the forward edge.
    int addEdge(int u, int v, long long cap) {
        int id = (int)es.size();
        g[u].push_back(id);
        es.push_back({v, cap});
        g[v].push_back(id + 1);
        es.push_back({u, 0});
        return id;
    }

    bool bfs(int s, int t) {
        level.assign(n, -1);
        std::queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int id : g[u])
                if (es[id].cap > 0 && level[es[id].to] < 0) {
                    level[es[id].to] = level[u] + 1;
                    q.push(es[id].to);
                }
        }
        return level[t] >= 0;
    }

    // Simulate one recursive blocking-flow search on the heap.
    long long dfs(int u, int t, long long f) {
        path.clear();
        bottleneck.clear();
        bottleneck.push_back(f);
        while (u != t) {
            int& cursor = it[u];
            while (cursor < static_cast<int>(g[u].size())) {
                int id = g[u][cursor];
                if (es[id].cap > 0 && level[es[id].to] == level[u] + 1)
                    break;
                ++cursor;
            }
            if (cursor == static_cast<int>(g[u].size())) {
                if (path.empty()) return 0;
                u = es[path.back() ^ 1].to;
                ++it[u];
                path.pop_back();
                bottleneck.pop_back();
            } else {
                int id = g[u][cursor];
                long long remaining = std::min(bottleneck.back(), es[id].cap);
                path.push_back(id);
                bottleneck.push_back(remaining);
                u = es[id].to;
            }
        }

        long long pushed = bottleneck.back();
        for (int id : path) {
            es[id].cap -= pushed;
            es[id ^ 1].cap += pushed;
        }
        return pushed;
    }

private:
    std::vector<int> path;
    std::vector<long long> bottleneck;

public:

    long long maxflow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            it.assign(n, 0);
            while (long long f = dfs(s, t, std::numeric_limits<long long>::max())) flow += f;
        }
        return flow;
    }
};
