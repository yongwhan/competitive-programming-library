// SPDX-License-Identifier: MIT
#ifndef CP_GRAPHS_GENERAL_WEIGHTED_MATCHING_HPP
#define CP_GRAPHS_GENERAL_WEIGHTED_MATCHING_HPP

#include <algorithm>
#include <cstdint>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// Dense Edmonds blossom. Maximize weight with unmatched vertices allowed.
// Vertices are 0-based. Self-loops and nonpositive edges are ignored.
// Four times the largest positive weight must fit in int64_t.
class GeneralWeightedMatching {
    using Weight = std::int64_t;
    struct Edge { int from = 0, to = 0; Weight weight = 0; };
    int n, last, stamp = 0;
    std::vector<std::vector<Edge>> edge;
    std::vector<std::vector<int>> cycle, child;
    std::vector<int> top, mate, parent, state, slack, seen;
    std::vector<Weight> dual;
    std::queue<int> queue;
    enum { free = -1, outer, inner };

    Weight gap(const Edge& e) const {
        return dual[e.from] + dual[e.to] - 2 * e.weight;
    }
    void offer(int u, int x) {
        if (!slack[x] || gap(edge[u][x]) < gap(edge[slack[x]][x]))
            slack[x] = u;
    }
    void refresh(int x) {
        slack[x] = 0;
        for (int u = 1; u <= n; ++u)
            if (top[u] != x && state[top[u]] == outer && edge[u][x].weight)
                offer(u, x);
    }
    void enqueue(int x) {
        if (x <= n) queue.push(x);
        else for (int y : cycle[x]) enqueue(y);
    }
    void set_top(int x, int b) {
        top[x] = b;
        if (x > n) for (int y : cycle[x]) set_top(y, b);
    }
    // Orient the cycle so the route from its base to x has even length.
    int orient(int b, int x) {
        auto& c = cycle[b];
        int k = int(std::find(c.begin(), c.end(), x) - c.begin());
        if (k % 2) {
            std::reverse(c.begin() + 1, c.end());
            k = int(c.size()) - k;
        }
        return k;
    }
    void link(int u, int v) {
        const Edge e = edge[u][v];
        mate[u] = e.to;
        if (u <= n) return;
        int x = child[u][e.from], k = orient(u, x);
        auto& c = cycle[u];
        for (int i = 0; i < k; ++i) link(c[i], c[i ^ 1]);
        link(x, v);
        std::rotate(c.begin(), c.begin() + k, c.end());
    }
    void augment(int u, int v) {
        for (;;) {
            int old = top[mate[u]];
            link(u, v);
            if (!old) return;
            u = top[parent[old]];
            link(old, u);
            v = old;
        }
    }
    int ancestor(int u, int v) {
        ++stamp;
        for (; u || v; std::swap(u, v)) {
            if (!u) continue;
            if (seen[u] == stamp) return u;
            seen[u] = stamp;
            u = top[mate[u]];
            if (u) u = top[parent[u]];
        }
        return 0;
    }
    void trace(int b, int u, int base) {
        for (int v; u != base; u = top[parent[v]]) {
            v = top[mate[u]];
            cycle[b].push_back(u);
            cycle[b].push_back(v);
            enqueue(v);
        }
    }
    void contract(int u, int v, int base) {
        int b = n + 1;
        while (b <= last && top[b]) ++b;
        last = std::max(last, b);
        dual[b] = 0;
        state[b] = outer;
        mate[b] = mate[base];
        cycle[b] = {base};
        trace(b, u, base);
        std::reverse(cycle[b].begin() + 1, cycle[b].end());
        trace(b, v, base);
        set_top(b, b);
        for (int x = 1; x <= last; ++x) edge[b][x] = edge[x][b] = {};
        std::fill(child[b].begin(), child[b].end(), 0);
        for (int y : cycle[b]) {
            for (int x = 1; x <= last; ++x) {
                const Edge e = edge[y][x];
                if (x != b && e.weight &&
                    (!edge[b][x].weight || gap(e) < gap(edge[b][x]))) {
                    edge[b][x] = e;
                    edge[x][b] = edge[x][y];
                }
            }
            for (int x = 1; x <= n; ++x)
                if (child[y][x]) child[b][x] = y;
        }
        refresh(b);
    }
    void expand(int b) {
        auto& c = cycle[b];
        for (int y : c) set_top(y, y);
        int x = child[b][edge[b][parent[b]].from];
        int k = orient(b, x);
        for (int i = 0; i < k; i += 2) {
            int a = c[i], o = c[i + 1];
            parent[a] = edge[o][a].from;
            state[a] = inner;
            state[o] = outer;
        }
        parent[x] = parent[b];
        state[x] = inner;
        for (int i = k + 1; i < int(c.size()); ++i) state[c[i]] = free;
        top[b] = 0;
        for (int y : c) {
            if (state[y] == inner) slack[y] = 0;
            else refresh(y);
            if (state[y] == outer) enqueue(y);
        }
    }
    bool tight(const Edge& e) {
        int u = top[e.from], v = top[e.to];
        if (state[v] == free) {
            int w = top[mate[v]];
            parent[v] = e.from;
            state[v] = inner;
            state[w] = outer;
            slack[v] = slack[w] = 0;
            enqueue(w);
        } else if (state[v] == outer) {
            int base = ancestor(u, v);
            if (base) contract(u, v, base);
            else {
                augment(u, v);
                augment(v, u);
                return true;
            }
        }
        return false;
    }
    bool stage() {
        std::fill(state.begin(), state.end(), free);
        std::fill(slack.begin(), slack.end(), 0);
        queue = {};
        for (int x = 1; x <= last; ++x) if (top[x] == x && !mate[x]) {
            state[x] = outer;
            enqueue(x);
        }
        if (queue.empty()) return false;
        for (;;) {
            while (!queue.empty()) {
                int u = queue.front();
                queue.pop();
                if (state[top[u]] == inner) continue;
                for (int v = 1; v <= n; ++v)
                    if (edge[u][v].weight && top[u] != top[v]) {
                        if (gap(edge[u][v])) offer(u, top[v]);
                        else if (tight(edge[u][v])) return true;
                    }
            }
            // Advance until an edge tightens, a blossom opens, or a dual hits 0.
            Weight d = std::numeric_limits<Weight>::max();
            for (int x = 1; x <= last; ++x) if (top[x] == x) {
                if (state[x] == inner && x > n) d = std::min(d, dual[x] / 2);
                if (slack[x] && state[x] != inner) {
                    Weight g = gap(edge[slack[x]][x]);
                    d = std::min(d, state[x] == outer ? g / 2 : g);
                }
            }
            for (int u = 1; u <= n; ++u)
                if (state[top[u]] == outer && dual[u] <= d) return false;
            for (int u = 1; u <= n; ++u) {
                if (state[top[u]] == outer) dual[u] -= d;
                if (state[top[u]] == inner) dual[u] += d;
            }
            for (int b = n + 1; b <= last; ++b) if (top[b] == b) {
                if (state[b] == outer) dual[b] += 2 * d;
                if (state[b] == inner) dual[b] -= 2 * d;
            }
            for (int x = 1; x <= last; ++x) {
                int u = slack[x];
                if (top[x] == x && u && top[u] != x && !gap(edge[u][x]))
                    if (tight(edge[u][x])) return true;
            }
            for (int b = n + 1; b <= last; ++b)
                if (top[b] == b && state[b] == inner && !dual[b]) expand(b);
        }
    }

public:
    explicit GeneralWeightedMatching(int vertices)
        : n(vertices), last(n), edge(2 * n + 1, std::vector<Edge>(2 * n + 1)),
          cycle(2 * n + 1), child(2 * n + 1, std::vector<int>(n + 1)),
          top(2 * n + 1), mate(top), parent(top), state(top), slack(top),
          seen(top), dual(2 * n + 1) {}

    void add_edge(int u, int v, Weight w) {
        ++u;
        ++v;
        if (u == v || w <= edge[u][v].weight) return;
        edge[u][v] = {u, v, w};
        edge[v][u] = {v, u, w};
    }

    // O(n^3) time, O(n^2) space. Unmatched vertices have partner -1.
    std::pair<Weight, std::vector<int>> solve() {
        last = n;
        stamp = 0;
        std::fill(seen.begin(), seen.end(), 0);
        std::fill(mate.begin(), mate.end(), 0);
        std::fill(top.begin(), top.end(), 0);
        Weight largest = 0;
        for (int u = 1; u <= n; ++u) {
            top[u] = child[u][u] = u;
            for (int v = 1; v <= n; ++v) largest = std::max(largest, edge[u][v].weight);
        }
        std::fill(dual.begin(), dual.end(), largest);
        while (stage()) {}
        Weight total = 0;
        std::vector<int> partner(n);
        for (int u = 1; u <= n; ++u) {
            partner[u - 1] = mate[u] - 1;
            if (u >= mate[u]) continue;
            const auto weight = edge[u][mate[u]].weight;
            if (weight > std::numeric_limits<Weight>::max() - total) {
                throw std::overflow_error("weighted matching total exceeds int64_t");
            }
            total += weight;
        }
        return {total, partner};
    }
};

} // namespace cp

#endif
