// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_DIRECTED_ARBORESCENCE_HPP
#define CP_PRINT_DIRECTED_ARBORESCENCE_HPP
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <vector>

namespace cp {
struct ArborescenceEdge {
    std::size_t from, to;
    std::int64_t weight;
};

inline std::optional<std::vector<std::size_t>> minimum_arborescence(
    std::size_t n, std::size_t root, const std::vector<ArborescenceEdge>& edges) {
    struct Node {
        std::int64_t cost = 0, lazy = 0;
        int l = 0, r = 0, rank = 0;
    };
    std::vector<Node> h(edges.size() + 1);
    auto subtract = [&](int x, std::int64_t delta) {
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
    const int v = int(n);
    std::vector<int> heap(2*v), parent(2*v), seen(2*v, -1), take(2*v);
    std::vector<std::vector<int>> children(2*v);
    std::iota(parent.begin(), parent.end(), 0);
    auto find = [&](int x) {
        while (x != parent[x]) x = parent[x] = parent[parent[x]];
        return x;
    };
    for (std::size_t i = 0; i < edges.size(); ++i) {
        auto e = edges[i];
        if (e.from == e.to || e.to == root) continue;
        h[i+1] = {e.weight, 0, 0, 0, 1};
        heap[e.to] = meld(meld, heap[e.to], int(i+1));
    }
    seen[root] = int(root);
    int used = v;
    std::vector<int> path;
    for (int s = 0; s < v; ++s) {
        path.clear();
        for (int x = find(s); seen[x] == -1;) {
            seen[x] = s;
            path.push_back(x);
            int& q = heap[x];
            int from;
            do {
                if (!q) return std::nullopt;
                take[x] = q;
                from = find(int(edges[q-1].from));
                push(q);
                q = meld(meld, h[q].l, h[q].r);
            } while (from == x);
            subtract(q, h[take[x]].cost);
            if (seen[from] != s) { x = from; continue; }
            // Contract the cycle on the current path suffix.
            x = used++;
            int y;
            do {
                y = path.back();
                path.pop_back();
                parent[y] = x;
                children[x].push_back(y);
                heap[x] = meld(meld, heap[x], heap[y]);
            } while (y != from);
        }
    }
    // Assign leaf intervals in the contraction forest, then expand top down.
    std::vector<int> size(used), left(used);
    std::fill_n(size.begin(), v, 1);
    for (int x = v; x < used; ++x)
        for (int y : children[x]) size[x] += size[y];
    int start = 0;
    for (int x = used; x-- > 0;) {
        if (parent[x] == x) { left[x] = start; start += size[x]; }
        int pos = left[x];
        for (int y : children[x]) { left[y] = pos; pos += size[y]; }
    }
    for (int x = used; x-- > v;) {
        int target = left[edges[take[x]-1].to];
        for (int y : children[x])
            if (left[y] <= target && target < left[y] + size[y]) take[y] = take[x];
    }
    std::vector<std::size_t> answer(n, edges.size());
    for (int x = 0; x < v; ++x) if (take[x]) answer[x] = take[x] - 1;
    return answer;
}
} // namespace cp
#endif
