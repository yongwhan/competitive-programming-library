#pragma once
#include <functional>
#include <queue>
#include <utility>
#include <vector>

namespace cplib {
struct SteinerVertices { long long cost; std::vector<char> used; };

// Undirected graph, 1..7 distinct terminals, nonnegative vertex costs.
// Total vertex cost <= 10^17. Returns cost -1 if impossible.
inline SteinerVertices steiner_vertices(const std::vector<std::vector<int>>& g,
                                        const std::vector<long long>& cost,
                                        const std::vector<int>& terminal) {
    constexpr long long inf = 1LL << 60;
    int n = (int)g.size(), masks = 1 << terminal.size();
    std::vector dp(masks, std::vector<long long>(n, inf));
    struct Trace { int split = 0, previous = -1; };
    std::vector trace(masks, std::vector<Trace>(n));
    for (int i = 0; i < (int)terminal.size(); ++i)
        dp[1 << i][terminal[i]] = cost[terminal[i]];
    for (int s = 1; s < masks; ++s) {
        for (int a = (s - 1) & s; a; a = (a - 1) & s) {
            int b = s ^ a;
            if (a > b) continue;
            for (int v = 0; v < n; ++v) {
                if (dp[a][v] == inf || dp[b][v] == inf) continue;
                long long candidate = dp[a][v] + dp[b][v] - cost[v];
                if (candidate < dp[s][v]) {
                    dp[s][v] = candidate;
                    trace[s][v] = {a, -1};
                }
            }
        }
        using Item = std::pair<long long, int>;
        std::priority_queue<Item, std::vector<Item>, std::greater<Item>> queue;
        for (int v = 0; v < n; ++v)
            if (dp[s][v] != inf) queue.push({dp[s][v], v});
        while (!queue.empty()) {
            auto [distance, u] = queue.top();
            queue.pop();
            if (distance != dp[s][u]) continue;
            for (int v : g[u]) {
                long long candidate = distance + cost[v];
                if (candidate < dp[s][v]) {
                    dp[s][v] = candidate;
                    trace[s][v] = {0, u};
                    queue.push({candidate, v});
                }
            }
        }
    }
    int all = masks - 1, root = terminal[0];
    if (dp[all][root] == inf) return {-1, {}};
    std::vector<char> used(n);
    std::vector seen(masks, std::vector<char>(n));
    std::vector<std::pair<int, int>> todo = {{all, root}};
    while (!todo.empty()) {
        auto [s, v] = todo.back();
        todo.pop_back();
        if (seen[s][v]) continue;
        seen[s][v] = used[v] = 1;
        auto [a, previous] = trace[s][v];
        if (a) {
            todo.push_back({a, v});
            todo.push_back({s ^ a, v});
        } else if (previous >= 0) {
            todo.push_back({s, previous});
        }
    }
    return {dp[all][root], used};
}
}  // namespace cplib
