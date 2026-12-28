#pragma once
#include <array>
#include <map>
#include <random>
#include <utility>
#include <vector>

class EulerTourForest {
    struct Node {
        int left = 0, right = 0, parent = 0, size = 1;
        unsigned long long priority = 0;
        long long weight = 0, sum = 0;
    };

    std::vector<Node> nodes{Node{}};
    std::vector<int> markers, free_arcs;
    std::map<std::pair<int, int>, std::array<int, 2>> edges;
    std::mt19937_64 rng;

    int size(int t) const { return t ? nodes[t].size : 0; }

    void pull(int t) {
        auto& a = nodes[t];
        a.size = 1 + size(a.left) + size(a.right);
        a.sum = a.weight + nodes[a.left].sum + nodes[a.right].sum;
        if (a.left) nodes[a.left].parent = t;
        if (a.right) nodes[a.right].parent = t;
    }

    int make_node(long long weight) {
        int t;
        if (free_arcs.empty()) {
            t = static_cast<int>(nodes.size());
            nodes.emplace_back();
        } else {
            t = free_arcs.back();
            free_arcs.pop_back();
        }
        nodes[t] = {0, 0, 0, 1, rng(), weight, weight};
        return t;
    }

    int root(int t) const {
        while (nodes[t].parent) t = nodes[t].parent;
        return t;
    }

    int rank(int t) const {
        int before = size(nodes[t].left);
        while (int p = nodes[t].parent) {
            if (nodes[p].right == t) before += 1 + size(nodes[p].left);
            t = p;
        }
        return before;
    }

    int detach(int t) {
        if (t) nodes[t].parent = 0;
        return t;
    }

    // The first k tokens go in the left result.
    std::pair<int, int> split(int t, int k) {
        if (!t) return {0, 0};
        int left_size = size(nodes[t].left);
        if (k <= left_size) {
            auto [a, b] = split(nodes[t].left, k);
            nodes[t].left = b;
            pull(t);
            return {a, detach(t)};
        }
        auto [a, b] = split(nodes[t].right, k - left_size - 1);
        nodes[t].right = a;
        pull(t);
        return {detach(t), b};
    }

    int merge(int a, int b) {
        if (!a || !b) return detach(a ? a : b);
        if (std::pair(nodes[a].priority, a) < std::pair(nodes[b].priority, b)) {
            nodes[a].right = merge(nodes[a].right, b);
            pull(a);
            return detach(a);
        }
        nodes[b].left = merge(a, nodes[b].left);
        pull(b);
        return detach(b);
    }

    int rotate_to(int token) {
        auto [a, b] = split(root(token), rank(token));
        return merge(b, a);
    }

    long long prefix(int t, int k) const {
        long long sum = 0;
        while (t) {
            const auto& a = nodes[t];
            int left_size = size(a.left);
            if (k <= left_size) {
                t = a.left;
            } else {
                sum += nodes[a.left].sum + a.weight;
                k -= left_size + 1;
                t = a.right;
            }
        }
        return sum;
    }

    static std::pair<int, int> key(int u, int v) {
        return u < v ? std::pair(u, v) : std::pair(v, u);
    }

public:
    EulerTourForest(const std::vector<long long>& weights, unsigned long long seed)
        : rng(seed) {
        nodes.reserve(3 * weights.size() + 1);
        markers.reserve(weights.size());
        for (long long x : weights) markers.push_back(make_node(x));
    }

    bool connected(int u, int v) const {
        return root(markers[u]) == root(markers[v]);
    }

    bool link(int u, int v) {
        if (connected(u, v)) return false;
        auto [a, b] = key(u, v);
        int first = rotate_to(markers[a]), second = rotate_to(markers[b]);
        int ab = make_node(0), ba = make_node(0);
        edges.emplace(std::pair(a, b), std::array{ab, ba});
        merge(merge(merge(first, ab), second), ba);
        return true;
    }

    bool cut(int u, int v) {
        auto it = edges.find(key(u, v));
        if (it == edges.end()) return false;
        auto [ab, ba] = it->second;
        int tour = rotate_to(ab);
        int boundary = rank(ba);
        auto [before, after] = split(tour, boundary);
        split(before, 1);
        split(after, 1);
        free_arcs.push_back(ab);
        free_arcs.push_back(ba);
        edges.erase(it);
        return true;
    }

    void add(int u, long long delta) {
        int t = markers[u];
        nodes[t].weight += delta;
        for (; t; t = nodes[t].parent) pull(t);
    }

    long long component_sum(int u) const {
        return nodes[root(markers[u])].sum;
    }

    // Sum on the v side of the existing edge (parent, v).
    long long subtree_sum(int v, int parent) const {
        auto [forward, backward] = edges.at(key(v, parent));
        if (parent > v) std::swap(forward, backward);
        int tour = root(forward);
        int from = rank(forward) + 1, to = rank(backward);
        long long sum = prefix(tour, to) - prefix(tour, from);
        return from > to ? sum + nodes[tour].sum : sum;
    }
};
