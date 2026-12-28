// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_LINK_CUT_TREE_HPP
#define CP_PRINT_LINK_CUT_TREE_HPP
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
using std::swap;
// The represented root may change. Public vertex IDs start at zero.
template<class T, class Op>
class LinkCutTree {
    struct Node {
        int child[2]{}, parent = 0;
        bool flipped = false;
        T value, forward, backward;
    };
    std::vector<Node> tree;
    std::vector<int> ancestors;
    Op op;

    bool auxiliary_root(int u) const {
        int p = tree[u].parent;
        return tree[p].child[0] != u && tree[p].child[1] != u;
    }
    void pull(int u) {
        auto& x = tree[u];
        auto& a = tree[x.child[0]];
        auto& b = tree[x.child[1]];
        x.forward = op(op(a.forward,x.value),b.forward);
        x.backward = op(op(b.backward,x.value),a.backward);
    }
    void flip(int u) {
        if (!u) return;
        auto& x = tree[u];
        swap(x.child[0],x.child[1]);
        swap(x.forward,x.backward);
        x.flipped = !x.flipped;
    }
    void push(int u) {
        if (!tree[u].flipped) return;
        flip(tree[u].child[0]);
        flip(tree[u].child[1]);
        tree[u].flipped = false;
    }
    bool side(int u) const { return tree[tree[u].parent].child[1] == u; }

    void rotate(int u) {
        int p = tree[u].parent, g = tree[p].parent;
        bool right = side(u);
        int middle = tree[u].child[!right];
        if (!auxiliary_root(p)) tree[g].child[side(p)] = u;
        tree[u].parent = g;
        tree[u].child[!right] = p;
        tree[p].parent = u;
        tree[p].child[right] = middle;
        if (middle) tree[middle].parent = p;
        pull(p);
        pull(u);
    }
    void splay(int u) {
        ancestors.assign(1,u);
        for (int v = u; !auxiliary_root(v);) ancestors.push_back(v = tree[v].parent);
        for (auto i = ancestors.size(); i--;) push(ancestors[i]);
        while (!auxiliary_root(u)) {
            int p = tree[u].parent;
            if (!auxiliary_root(p)) rotate(side(u) == side(p) ? p : u);
            rotate(u);
        }
    }
    void access(int u) {
        int suffix = 0;
        for (int v = u; v; v = tree[v].parent) {
            splay(v);
            tree[v].child[1] = suffix;
            if (suffix) tree[suffix].parent = v;
            pull(v);
            suffix = v;
        }
        splay(u);
    }
    void reroot(int u) { access(u); flip(u); }
    int root(int u) {
        access(u);
        push(u);
        while (tree[u].child[0]) {
            u = tree[u].child[0];
            push(u);
        }
        splay(u);
        return u;
    }
    static int id(std::size_t v) { return static_cast<int>(v)+1; }

public:
    LinkCutTree(const std::vector<T>& values, const T& identity, Op combine)
        : tree(1,Node{{0,0},0,false,identity,identity,identity}), op(combine) {
        tree.reserve(values.size()+1);
        for (const auto& v : values) tree.push_back(Node{{0,0},0,false,v,v,v});
    }
    bool link(std::size_t a, std::size_t b) {
        int u = id(a), v = id(b);
        reroot(u);
        if (root(v) == u) return false;
        tree[u].parent = v;
        return true;
    }
    bool cut(std::size_t a, std::size_t b) {
        int u = id(a), v = id(b);
        reroot(u);
        access(v);
        if (tree[v].child[0] != u || tree[u].child[1]) return false;
        tree[v].child[0] = tree[u].parent = 0;
        pull(v);
        return true;
    }
    void set(std::size_t vertex, T value) {
        int u = id(vertex);
        access(u);
        tree[u].value = value;
        pull(u);
    }
    std::optional<T> path_fold(std::size_t a, std::size_t b) {
        int u = id(a), v = id(b);
        reroot(u);
        if (root(v) != u) return std::nullopt;
        access(v);
        return tree[v].forward;
    }
};
} // namespace cp
#endif
