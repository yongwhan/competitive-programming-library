#pragma once
#include "hld.h"

template <class T>
struct BiFold { T forward, reverse; };

template <class T, class Op>
struct BiJoin {
    Op op;
    BiFold<T> operator()(const BiFold<T>& a, const BiFold<T>& b) const {
        return {op(a.forward, b.forward), op(b.reverse, a.reverse)};
    }
};

template <class T, class Op>
T orderedPath(const HLD<BiFold<T>, BiJoin<T, Op>>& h, int u, int v,
              bool edges = false) {
    const Op& op = h.op.op;
    T left = h.id.forward, right = h.id.forward;
    while (h.head[u] != h.head[v]) {
        int a = h.head[u], b = h.head[v];
        if (h.depth[a] >= h.depth[b]) {
            auto part = h.tree.query(h.pos[a], h.pos[u] + 1);
            left = op(left, part.reverse);
            u = h.par[a];
        } else {
            auto part = h.tree.query(h.pos[b], h.pos[v] + 1);
            right = op(part.forward, right);
            v = h.par[b];
        }
    }
    if (h.depth[u] <= h.depth[v]) {
        auto part = h.tree.query(h.pos[u] + edges, h.pos[v] + 1);
        return op(op(left, part.forward), right);
    }
    auto part = h.tree.query(h.pos[v] + edges, h.pos[u] + 1);
    return op(op(left, part.reverse), right);
}
