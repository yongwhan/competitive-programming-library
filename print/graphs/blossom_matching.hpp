// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_BLOSSOM_MATCHING_HPP
#define CP_PRINT_BLOSSOM_MATCHING_HPP
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <vector>

namespace cp {
using AdjacencyList = std::vector<std::vector<std::size_t>>;

// Edges appear in both directions. An unmatched vertex has mate n.
inline std::vector<std::size_t> blossom_matching(const AdjacencyList& graph) {
    int n = static_cast<int>(graph.size());
    std::vector<int> mate(n, n), parent(n), base(n);
    std::vector<bool> outer(n), seen(n), cycle(n);
    std::vector<int> queue;
    auto ancestor = [&](int v) { return base[parent[mate[v]]]; };

    // The two outer paths meet at the base of the odd cycle.
    auto common_base = [&](int u, int v) {
        std::fill(seen.begin(), seen.end(), false);
        for (u = base[u]; ; u = ancestor(u)) {
            seen[u] = true;
            if (mate[u] == n) break;
        }
        for (v = base[v]; !seen[v]; v = ancestor(v)) {}
        return v;
    };
    auto mark = [&](int v, int child, int root) {
        while (base[v] != root) {
            int w = mate[v];
            cycle[base[v]] = cycle[base[w]] = true;
            parent[v] = child;
            child = w;
            v = parent[w];
        }
    };

    auto search = [&](int root) {
        std::iota(base.begin(), base.end(), 0);
        std::fill(parent.begin(), parent.end(), n);
        std::fill(outer.begin(), outer.end(), false);
        queue.assign(1, root);
        outer[root] = true;
        for (std::size_t i = 0; i < queue.size(); ++i) {
            int u = queue[i];
            for (int v : graph[u]) {
                if (base[u] == base[v] || mate[u] == v) continue;
                if (outer[v]) {
                    int root_base = common_base(u, v);
                    std::fill(cycle.begin(), cycle.end(), false);
                    mark(u, v, root_base);
                    mark(v, u, root_base);
                    for (int w = 0; w < n; ++w) if (cycle[base[w]]) {
                        base[w] = root_base;
                        if (!outer[w]) { outer[w] = true; queue.push_back(w); }
                    }
                } else if (parent[v] == n) {
                    parent[v] = u;
                    if (mate[v] == n) return v;
                    outer[mate[v]] = true;
                    queue.push_back(mate[v]);
                }
            }
        }
        return n;
    };

    for (int root = 0; root < n; ++root) if (mate[root] == n) {
        for (int v = search(root); v != n;) {
            int u = parent[v], next = mate[u];
            mate[v] = u;
            mate[u] = v;
            v = next;
        }
    }
    return {mate.begin(), mate.end()};
}
} // namespace cp
#endif
