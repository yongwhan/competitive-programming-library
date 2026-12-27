// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_PERSISTENT_LAZY_SEGMENT_TREE_HPP
#define CP_PRINT_PERSISTENT_LAZY_SEGMENT_TREE_HPP
#include <cstddef>
#include <deque>
#include <optional>
#include <vector>

namespace cp {
template<class T, class Tag, class Op, class Map, class Compose>
class PersistentLazySegmentTree {
public:
    using Root = std::size_t;

private:
    using Lazy = std::optional<Tag>;
    struct Node { Root left, right; T value; Lazy tag; };
    struct View { Root root; Lazy extra; };
    Root n, initial = 0;
    T identity;
    Op op;
    Map map;
    Compose compose;
    std::deque<Node> tree;

    Root save(Node node) {
        tree.push_back(node);
        return tree.size() - 1;
    }

    Root join(Root a, Root b) {
        return save({a, b, op(tree[a].value, tree[b].value), {}});
    }

    Root build(const std::vector<T>& a, Root l, Root r) {
        if (r-l == 1) return save({0, 0, a[l], {}});
        Root m = l + (r-l)/2;
        return join(build(a, l, m), build(a, m, r));
    }

    Lazy merge(Lazy newer, Lazy older) const {
        if (!newer) return older;
        return older ? Lazy{compose(*newer, *older)} : newer;
    }

    View child(View view, bool right) const {
        const auto& node = tree[view.root];
        return {right ? node.right : node.left, merge(view.extra, node.tag)};
    }

    T value(View view, Root length) const {
        const auto& node = tree[view.root];
        return view.extra ? map(*view.extra, node.value, length) : node.value;
    }

    Root materialize(View view, Root length) {
        if (!view.extra) return view.root;
        auto node = tree[view.root];
        node.value = value(view, length);
        node.tag = merge(view.extra, node.tag);
        return save(node);
    }

    // Take the source inside [a,b), and the destination elsewhere.
    Root replace(View dest, View src, Root l, Root r, Root a, Root b) {
        if (b <= l || r <= a) return materialize(dest, r-l);
        if (a <= l && r <= b) return materialize(src, r-l);
        Root m = l + (r-l)/2;
        return join(replace(child(dest, false), child(src, false), l, m, a, b),
                    replace(child(dest, true), child(src, true), m, r, a, b));
    }

    T query(View view, Root l, Root r, Root a, Root b) const {
        if (b <= l || r <= a) return identity;
        if (a <= l && r <= b) return value(view, r-l);
        Root m = l + (r-l)/2;
        return op(query(child(view, false), l, m, a, b),
                  query(child(view, true), m, r, a, b));
    }

public:
    // compose(newer, older) applies the older action first.
    PersistentLazySegmentTree(const std::vector<T>& a, T identity, Op op,
                              Map map, Compose compose)
        : n(a.size()), identity(identity), op(op), map(map), compose(compose) {
        if (n) initial = build(a, 0, n);
    }
    Root initial_root() const { return initial; }
    Root apply(Root root, Root a, Root b, Tag tag) {
        return a == b ? root : replace({root, {}}, {root, tag}, 0, n, a, b);
    }
    Root copy_range(Root dest, Root source, Root a, Root b) {
        return a == b || dest == source ? dest : replace({dest, {}}, {source, {}}, 0, n, a, b);
    }
    T fold(Root root, Root a, Root b) const {
        return a == b ? identity : query({root, {}}, 0, n, a, b);
    }
};
} // namespace cp
#endif
