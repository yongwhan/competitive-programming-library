// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_LAZY_SEGMENT_TREE_HPP
#define CP_PRINT_LAZY_SEGMENT_TREE_HPP
#include <cstddef>
#include <optional>
#include <vector>

namespace cp {
// compose(newer, older) applies older first.
template<class T, class Tag, class Op, class Map, class Compose>
class LazySegmentTree {
    using Index = std::size_t;
    Index n;
    T identity;
    Op op;
    Map map;
    Compose compose;
    std::vector<T> tree;
    std::vector<std::optional<Tag>> pending;

    void build(Index i, Index l, Index r, const std::vector<T>& values) {
        if (r - l == 1) { tree[i] = values[l]; return; }
        Index m = (l + r) / 2;
        build(2*i, l, m, values);
        build(2*i+1, m, r, values);
        pull(i);
    }

    void pull(Index i) { tree[i] = op(tree[2*i], tree[2*i+1]); }

    void apply_node(Index i, Index length, const Tag& tag) {
        tree[i] = map(tag, tree[i], length);
        pending[i] = pending[i] ? compose(tag, *pending[i]) : tag;
    }

    void push(Index i, Index l, Index m, Index r) {
        if (!pending[i]) return;
        apply_node(2*i, m - l, *pending[i]);
        apply_node(2*i+1, r - m, *pending[i]);
        pending[i].reset();
    }

    void update(Index i, Index l, Index r, Index a, Index b, const Tag& tag) {
        if (b <= l || r <= a) return;
        if (a <= l && r <= b) { apply_node(i, r - l, tag); return; }
        Index m = (l + r) / 2;
        push(i, l, m, r);
        update(2*i, l, m, a, b, tag);
        update(2*i+1, m, r, a, b, tag);
        pull(i);
    }

    T query(Index i, Index l, Index r, Index a, Index b) {
        if (b <= l || r <= a) return identity;
        if (a <= l && r <= b) return tree[i];
        Index m = (l + r) / 2;
        push(i, l, m, r);
        return op(query(2*i, l, m, a, b), query(2*i+1, m, r, a, b));
    }

public:
    LazySegmentTree(const std::vector<T>& values, T identity, Op op,
                    Map map, Compose compose)
        : n(values.size()), identity(identity), op(op), map(map), compose(compose),
          tree(4*n + 1, identity), pending(tree.size()) {
        if (n) build(1, 0, n, values);
    }

    void apply(Index l, Index r, const Tag& tag) {
        if (l < r) update(1, 0, n, l, r, tag);
    }

    T fold(Index l, Index r) { return l < r ? query(1, 0, n, l, r) : identity; }
};
} // namespace cp
#endif
