// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_DIRECTED_ARBORESCENCE_HPP
#define CP_PRINT_DIRECTED_ARBORESCENCE_HPP
#include "../notation.hpp"
#include <cstddef>
#include <cstdint>
#include <deque>
#include <optional>
#include <utility>
#include <vector>
#include "data-structures/rollback_union_find.hpp"

namespace cp {
using Indices = std::vector<std::size_t>;
using Ints = std::vector<int>;
using std::int64_t;
using std::optional;
using std::size_t;
using std::swap;
using std::vector;

struct ArborescenceEdge { size_t from,to; int64_t weight; };

// Adapted from KACTL DirectedMST.h, CC0, with iterative heap melding and edge IDs.
// https://github.com/kth-competitive-programming/kactl/blob/9e037d40fb003cc5cf3d2db6c54c13bca2ff83e4/content/graph/DirectedMST.h
inline optional<Indices> minimum_arborescence(
    size_t n, size_t root, const vector<ArborescenceEdge>& edges) {
    struct Node {
        int64_t w{}, delta{};
        Node *l{}, *r{};

        void push() {
            w += delta;
            if (l) l->delta += delta;
            if (r) r->delta += delta;
            delta = 0;
        }
    };
    auto meld = [](Node* a, Node* b) {
        Node *root, **out = &root;
        while (a && b) {
            a->push();
            b->push();
            if (a->w > b->w) swap(a,b);
            *out = a;
            out = &a->l;
            auto r = a->r;
            a->r = a->l;
            a = r;
        }
        *out = a ? a : b;
        return root;
    };
    RollbackUnionFind uf(n);
    vector<Node> nodes(edges.size());
    vector<Node*> heap(n);
    CP_FOR(i,edges.size()) {
        auto b = edges[i].to;
        nodes[i].w = edges[i].weight;
        heap[b] = meld(heap[b],&nodes[i]);
    }

    auto dest = [&](int e) { return uf.find(edges[e].to); };
    Ints seen(n,-1), path(n), selected(n), in(n,-1);
    struct Cycle { int u; size_t time; Ints edges; };
    std::deque<Cycle> cycles;
    seen[root] = root;
    CP_FOR(s,int(n)) {
        int u = s, k = 0;
        while (seen[u] < 0) {
            auto p = heap[u];
            if (!p) return {};
            int e = p-nodes.data();
            // Applying the existing tag and subtracting the effective key
            // from its children amounts to subtracting the unpropagated key.
            p->delta = -p->w;
            p->push();
            heap[u] = meld(p->l,p->r);
            selected[k] = e;
            path[k++] = u;
            seen[u] = s;
            u = uf.find(edges[e].from);
            if (seen[u] == s) {
                Node* merged = nullptr;
                int end = k, v;
                auto time = uf.snapshot();
                do {
                    v = path[--k];
                    merged = meld(merged,heap[v]);
                } while (uf.unite(u,v));
                u = uf.find(u);
                heap[u] = merged;
                seen[u] = -1;
                cycles.push_front({u,time,{selected.begin()+k,selected.begin()+end}});
            }
        }
        CP_FOR(i,k) in[dest(selected[i])] = selected[i];
    }

    for (auto& [u,time,cycle] : cycles) {
        uf.rollback(time);
        auto e = in[u];
        for (auto a : cycle) in[dest(a)] = a;
        in[dest(e)] = e;
    }
    Indices result(n,edges.size());
    CP_FOR(v,n) if (in[v] >= 0) result[v] = in[v];
    return result;
}
} // namespace cp
#endif
