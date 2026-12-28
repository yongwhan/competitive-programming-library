// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_DOMINATOR_TREE_HPP
#define CP_PRINT_DOMINATOR_TREE_HPP
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <optional>
#include <vector>

namespace cp {
using std::min;
using AdjacencyList = std::vector<std::vector<std::size_t>>;

// Number reachable vertices by DFS preorder. Index zero means absent.
inline std::vector<std::optional<std::size_t>> dominator_tree(
    const AdjacencyList& g, std::size_t source) {
    using V = std::size_t;
    std::vector<V> number(g.size()), cursor(g.size()), stack{source};
    std::vector<V> vertex{g.size(), source}, parent{0, 0};
    number[source] = 1;
    while (!stack.empty()) {
        V v = stack.back();
        if (cursor[v] == g[v].size()) { stack.pop_back(); continue; }
        V u = g[v][cursor[v]++];
        if (!number[u]) {
            number[u] = vertex.size();
            vertex.push_back(u);
            parent.push_back(number[v]);
            stack.push_back(u);
        }
    }
    V n = vertex.size();
    AdjacencyList incoming(n), bucket(n);
    for (V i = 1; i < n; ++i) {
        for (V u : g[vertex[i]]) incoming[number[u]].push_back(i);
    }
    std::vector<V> semi(n), label(n), link(n), dom(n);
    std::iota(semi.begin(), semi.end(), V{0});
    label = semi;
    auto eval = [&](V v) {
        stack.clear();
        for (V x = v; link[link[x]]; x = link[x]) stack.push_back(x);
        while (!stack.empty()) {
            V x = stack.back(), p = link[x];
            stack.pop_back();
            if (semi[label[p]] < semi[label[x]]) label[x] = label[p];
            link[x] = link[p];
        }
        return label[v];
    };
    for (V w = n; --w > 1;) {
        for (V v : incoming[w]) semi[w] = min(semi[w], semi[eval(v)]);
        bucket[semi[w]].push_back(w);
        V p = link[w] = parent[w];
        for (V v : bucket[p]) {
            V best = eval(v);
            dom[v] = semi[best] < semi[v] ? best : p;
        }
        bucket[p].clear();
    }
    std::vector<std::optional<V>> result(g.size());
    result[source] = source;
    for (V w = 2; w < n; ++w) {
        if (dom[w] != semi[w]) dom[w] = dom[dom[w]];
        result[vertex[w]] = vertex[dom[w]];
    }
    return result;
}
} // namespace cp
#endif
