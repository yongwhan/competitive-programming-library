#pragma once
#include <algorithm>
#include <vector>

// Tarjan's strongly connected components in O(V + E).
// After run(): comp[v] in [0, ncomps). Components are numbered in reverse
// topological order: for any edge u -> v with comp[u] != comp[v],
// comp[u] > comp[v]. (Sinks of the condensation get the smallest ids.)
struct SCC {
    int n, ncomps = 0, timer = 0;
    std::vector<std::vector<int>> g;
    std::vector<int> comp, low, num, stk;

    explicit SCC(int n_) : n(n_), g(n_), comp(n_, -1), low(n_, 0), num(n_, 0) {}

    void addEdge(int u, int v) { g[u].push_back(v); }

    void run() {
        for (int i = 0; i < n; ++i)
            if (!num[i]) dfs(i);
    }

  private:
    void dfs(int u) {
        low[u] = num[u] = ++timer;
        stk.push_back(u);
        for (int v : g[u]) {
            if (!num[v]) {
                dfs(v);
                low[u] = std::min(low[u], low[v]);
            } else if (comp[v] < 0) {
                low[u] = std::min(low[u], num[v]);
            }
        }
        if (low[u] == num[u]) {
            while (true) {
                int v = stk.back();
                stk.pop_back();
                comp[v] = ncomps;
                if (v == u) break;
            }
            ++ncomps;
        }
    }
};
