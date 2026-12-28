// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_DIRECTED_ARBORESCENCE_HPP
#define CP_PRINT_DIRECTED_ARBORESCENCE_HPP
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>
#include "data-structures/rollback_disjoint_set.hpp"

namespace cp {
using Indices = std::vector<std::size_t>;
using Ints = std::vector<int>;
using std::int64_t;
using std::optional;
using std::size_t;
using std::vector;

struct ArborescenceEdge {
    size_t from, to;
    int64_t weight;
};

inline optional<Indices> minimum_arborescence(
    size_t n, size_t root, const vector<ArborescenceEdge>& edges) {
    struct Node {
        int64_t cost = 0, lazy = 0;
        int l = 0, r = 0, rank = 0;
    };
    vector<Node> h(edges.size() + 1);
    auto subtract = [&](int x, int64_t delta) {
        if (x) { h[x].cost -= delta; h[x].lazy += delta; }
    };
    auto push = [&](int x) {
        subtract(h[x].l, h[x].lazy);
        subtract(h[x].r, h[x].lazy);
        h[x].lazy = 0;
    };
    auto meld = [&](auto&& self, int a, int b) -> int {
        if (!a || !b) return a ? a : b;
        if (h[a].cost > h[b].cost) std::swap(a, b);
        push(a);
        h[a].r = self(self, h[a].r, b);
        if (h[h[a].l].rank < h[h[a].r].rank) std::swap(h[a].l, h[a].r);
        h[a].rank = h[h[a].r].rank + 1;
        return a;
    };
    struct Cycle { int vertex; size_t snap; Ints arcs; };
    RollbackDisjointSet dsu(n);
    vector<Cycle> cycles;
    Ints heap(n), seen(n,-1), take(n), path;
    for (size_t i = 0; i < edges.size(); ++i) {
        auto e = edges[i];
        if (e.from == e.to || e.to == root) continue;
        h[i+1] = {e.weight, 0, 0, 0, 1};
        heap[e.to] = meld(meld, heap[e.to], int(i+1));
    }
    seen[root] = root;
    for (int s = 0; s < int(n); ++s) {
        path.clear();
        for (int x = dsu.find(s); seen[x] < 0;) {
            seen[x] = s;
            path.push_back(x);
            int& q = heap[x];
            int from;
            do {
                if (!q) return {};
                take[x] = q;
                from = dsu.find(edges[q-1].from);
                push(q);
                q = meld(meld,h[q].l,h[q].r);
            } while (from == x);
            subtract(q,h[take[x]].cost);
            if (seen[from] != s) { x = from; continue; }

            auto& cycle = cycles.emplace_back(Cycle{from,dsu.snapshot(),{}});
            int merged = 0, y;
            do {
                y = path.back();
                path.pop_back();
                cycle.arcs.push_back(take[y]);
                merged = meld(meld,merged,heap[y]);
                dsu.unite(from,y);
            } while (y != from);
            x = dsu.find(from);
            heap[x] = merged;
            seen[x] = -1;
        }
    }
    auto dest = [&](int arc) { return dsu.find(edges[arc-1].to); };
    for (auto it = cycles.rbegin(); it != cycles.rend(); ++it) {
        int entering = take[dsu.find(it->vertex)];
        dsu.rollback(it->snap);
        for (int arc : it->arcs) take[dest(arc)] = arc;
        take[dest(entering)] = entering;
    }
    Indices answer(n,edges.size());
    for (size_t v = 0; v < n; ++v) if (take[v]) answer[v] = take[v]-1;
    return answer;
}
} // namespace cp
#endif
