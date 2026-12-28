#pragma once
#include <algorithm>
#include <optional>
#include <vector>

class LinkCutSum {
    struct Node {
        int child[2] = {0,0}, parent = 0;
        bool reversed = false;
        long long value = 0, sum = 0;
    };
    std::vector<Node> tree;
    std::vector<int> ancestors;

    bool aux_root(int x) const {
        int p = tree[x].parent;
        return !p || (tree[p].child[0] != x && tree[p].child[1] != x);
    }
    void pull(int x) {
        auto& node = tree[x];
        node.sum = tree[node.child[0]].sum + node.value + tree[node.child[1]].sum;
    }
    void reverse(int x) {
        if (!x) return;
        std::swap(tree[x].child[0], tree[x].child[1]);
        tree[x].reversed = !tree[x].reversed;
    }
    void push(int x) {
        if (!tree[x].reversed) return;
        reverse(tree[x].child[0]);
        reverse(tree[x].child[1]);
        tree[x].reversed = false;
    }
    void rotate(int x) {
        int p = tree[x].parent, g = tree[p].parent;
        int side = tree[p].child[1] == x;
        int middle = tree[x].child[side^1];
        if (!aux_root(p)) tree[g].child[tree[g].child[1] == p] = x;
        tree[x].parent = g;
        tree[x].child[side^1] = p;
        tree[p].parent = x;
        tree[p].child[side] = middle;
        if (middle) tree[middle].parent = p;
        pull(p);
        pull(x);
    }
    void splay(int x) {
        ancestors.clear();
        for (int y = x;; y = tree[y].parent) {
            ancestors.push_back(y);
            if (aux_root(y)) break;
        }
        for (auto it = ancestors.rbegin(); it != ancestors.rend(); ++it)
            push(*it);
        while (!aux_root(x)) {
            int p = tree[x].parent, g = tree[p].parent;
            if (!aux_root(p)) {
                bool same = (tree[p].child[1] == x) == (tree[g].child[1] == p);
                rotate(same ? p : x);
            }
            rotate(x);
        }
    }
    void access(int x) {
        int last = 0;
        for (int y = x; y; y = tree[y].parent) {
            splay(y);
            tree[y].child[1] = last;
            if (last) tree[last].parent = y;
            pull(y);
            last = y;
        }
        splay(x);
    }
    void make_root(int x) {
        access(x);
        reverse(x);
    }
    int represented_root(int x) {
        access(x);
        push(x);
        while (tree[x].child[0]) {
            x = tree[x].child[0];
            push(x);
        }
        splay(x);
        return x;
    }

public:
    // Vertex IDs are 1..values.size(). Index zero is the empty node.
    explicit LinkCutSum(const std::vector<long long>& values) : tree(values.size()+1) {
        for (int i = 0; i < int(values.size()); ++i)
            tree[i+1].value = tree[i+1].sum = values[i];
    }
    bool connected(int u, int v) {
        int root = represented_root(u);
        return root == represented_root(v);
    }
    bool link(int u, int v) {
        make_root(u);
        if (represented_root(v) == u) return false;
        tree[u].parent = v;
        return true;
    }
    bool cut(int u, int v) {
        make_root(u);
        access(v);
        if (tree[v].child[0] != u || tree[u].child[1]) return false;
        tree[v].child[0] = 0;
        tree[u].parent = 0;
        pull(v);
        return true;
    }
    void assign(int u, long long value) {
        access(u);
        tree[u].value = value;
        pull(u);
    }
    std::optional<long long> path_sum(int u, int v) {
        make_root(u);
        if (represented_root(v) != u) return std::nullopt;
        access(v);
        return tree[v].sum;
    }
};
