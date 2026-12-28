// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_DIRECTED_ARBORESCENCE_HPP
#define CP_PRINT_DIRECTED_ARBORESCENCE_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>
#include "data-structures/rollback_disjoint_set.hpp"

namespace cp {
using Indices = std::vector<std::size_t>;
using Ints = std::vector<int>;
using std::int64_t;
using std::optional;
using std::pair;
using std::size_t;
using std::swap;
using std::vector;

struct ArborescenceEdge { size_t from,to; int64_t weight; };

inline optional<Indices> minimum_arborescence(
    size_t n, size_t root, const vector<ArborescenceEdge>& edges) {
    struct Heap {
        struct Node { int64_t w = 0, lazy = 0; int l = 0, r = 0, rank = 0; };
        vector<Node> a;
        void lower(int u, int64_t d) {
            if (u) { a[u].w -= d; a[u].lazy += d; }
        }
        pair<int,int> children(int u) {
            auto& [w,d,l,r,k] = a[u];
            lower(l,d);
            lower(r,d);
            d = 0;
            return {l,r};
        }
        int meld(int u, int v) {
            if (!u || !v) return u|v;
            if (a[u].w > a[v].w) swap(u,v);
            auto [l,r] = children(u);
            r = meld(r,v);
            if (a[l].rank < a[r].rank) swap(l,r);
            a[u].l = l;
            a[u].r = r;
            a[u].rank = a[r].rank+1;
            return u;
        }
        int pop(int u) {
            auto [l,r] = children(u);
            return meld(l,r);
        }
    } h{vector<Heap::Node>(edges.size()+1)};
    struct Cycle { int rep; size_t snap; Ints arcs; };
    vector<Cycle> cycles;
    RollbackDisjointSet dsu(n);
    Ints heap(n), seen(n,-1), take(n), path;
    CP_FOR(i,edges.size()) {
        auto e = edges[i];
        if (e.from == e.to || e.to == root) continue;
        h.a[i+1].w = e.weight;
        h.a[i+1].rank = 1;
        heap[e.to] = h.meld(heap[e.to],i+1);
    }
    auto dest = [&](int e) { return dsu.find(edges[e-1].to); };
    seen[root] = root;
    CP_FOR(s,int(n)) {
        path.clear();
        for (int u = dsu.find(s); seen[u] < 0;) {
            seen[u] = s;
            auto& q = heap[u];
            int e, v;
            do {
                if (!q) return {};
                e = q;
                q = h.pop(q);
                v = dsu.find(edges[e-1].from);
            } while (v == u);
            take[u] = e;
            path.push_back(u);
            h.lower(q,h.a[e].w);
            if (seen[v] != s) { u = v; continue; }

            auto& cycle = cycles.emplace_back(Cycle{v,dsu.snapshot(),{}});
            int merged = 0, x;
            do {
                x = path.back();
                path.pop_back();
                cycle.arcs.push_back(take[x]);
                merged = h.meld(merged,heap[x]);
                dsu.unite(v,x);
            } while (x != v);
            u = dsu.find(v);
            heap[u] = merged;
            seen[u] = -1;
        }
    }
    for (auto it = cycles.rbegin(); it != cycles.rend(); ++it) {
        auto& [u,snap,arcs] = *it;
        int e = take[dsu.find(u)];
        dsu.rollback(snap);
        for (int a : arcs) take[dest(a)] = a;
        take[dest(e)] = e;
    }
    Indices answer(n,edges.size());
    CP_FOR(v,n) if (take[v]) answer[v] = take[v]-1;
    return answer;
}
} // namespace cp
#endif
