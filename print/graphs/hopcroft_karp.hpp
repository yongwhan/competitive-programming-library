// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HOPCROFT_KARP_HPP
#define CP_PRINT_HOPCROFT_KARP_HPP
#include <algorithm>
#include <cstddef>
#include <vector>
#include "graphs/unweighted_graph.hpp"

namespace cp {
struct BipartiteMatching {
    std::vector<std::size_t> left_to_right, right_to_left;
    std::size_t size = 0;
};

inline BipartiteMatching hopcroft_karp(const AdjacencyList& graph, std::size_t m) {
    auto n = graph.size(), inf = n + 1;
    BipartiteMatching result{std::vector<std::size_t>(n,m), std::vector<std::size_t>(m,n)};
    auto& left = result.left_to_right;
    auto& right = result.right_to_left;
    std::vector<std::size_t> dist(n), cursor(n), queue, path;
    while (true) {
        std::fill(dist.begin(), dist.end(), inf);
        queue.clear();
        for (std::size_t u = 0; u < n; ++u) if (left[u] == m) {
            dist[u] = 0;
            queue.push_back(u);
        }
        auto shortest = inf;
        for (std::size_t i = 0; i < queue.size(); ++i) {
            auto u = queue[i], next = dist[u] + 1;
            if (next > shortest) break;
            for (auto v : graph[u]) {
                auto mate = right[v];
                if (mate == n) shortest = next;
                else if (next < shortest && dist[mate] == inf) {
                    dist[mate] = next;
                    queue.push_back(mate);
                }
            }
        }
        if (shortest == inf) return result;
        std::fill(cursor.begin(), cursor.end(), 0);
        for (auto root : queue) if (dist[root] == 0 && left[root] == m) {
            path.assign(1, root);
            while (!path.empty()) {
                auto u = path.back(), next = dist[u] + 1;
                if (cursor[u] == graph[u].size()) {
                    dist[u] = inf;
                    path.pop_back();
                    continue;
                }
                auto v = graph[u][cursor[u]++], mate = right[v];
                if (mate == n && next == shortest) {
                    for (auto i = path.size(); i-- > 0;) {
                        auto w = path[i], old = left[w];
                        left[w] = v;
                        right[v] = w;
                        v = old;
                    }
                    path.clear();
                    ++result.size;
                } else if (mate != n && next < shortest && dist[mate] == next) path.push_back(mate);
            }
        }
    }
}
} // namespace cp
#endif
