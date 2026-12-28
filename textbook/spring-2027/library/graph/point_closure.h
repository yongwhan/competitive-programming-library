#pragma once
#include <algorithm>
#include <map>
#include <utility>
#include <vector>

namespace cplib {

struct ClosureDSU {
    struct Merge { int keep, child; long long gain; };
    std::vector<int> parent, xs, ys;
    std::vector<Merge> history;
    long long total = 0;

    ClosureDSU(int nx, int ny) : parent(nx + ny), xs(nx + ny), ys(nx + ny) {
        for (int i = 0; i < nx + ny; ++i) {
            parent[i] = i;
            xs[i] = i < nx;
            ys[i] = i >= nx;
        }
    }

    int root(int v) const {
        while (v != parent[v]) v = parent[v];
        return v;
    }

    void merge(int u, int v) {
        u = root(u);
        v = root(v);
        if (u == v) return;
        if (xs[u] + ys[u] < xs[v] + ys[v]) std::swap(u, v);
        long long gain = 1LL * xs[u] * ys[v] + 1LL * xs[v] * ys[u];
        history.push_back({u, v, gain});
        parent[v] = u;
        xs[u] += xs[v];
        ys[u] += ys[v];
        total += gain;
    }

    void restore(std::size_t snapshot) {
        while (history.size() > snapshot) {
            auto [u, v, gain] = history.back();
            history.pop_back();
            parent[v] = v;
            xs[u] -= xs[v];
            ys[u] -= ys[v];
            total -= gain;
        }
    }
};

// Return the closure size after each toggle, from an initially empty set.
inline std::vector<long long> point_closure_sizes(
    const std::vector<std::pair<int, int>>& toggles) {
    int q = (int)toggles.size(), base = 1;
    while (base < q) base *= 2;
    std::vector<std::vector<std::pair<int, int>>> tree(2 * base);
    std::map<int, int> xs, ys;
    std::map<std::pair<int, int>, int> start;
    auto cover = [&](int l, int r, std::pair<int, int> edge) {
        for (l += base, r += base; l < r; l /= 2, r /= 2) {
            if (l & 1) tree[l++].push_back(edge);
            if (r & 1) tree[--r].push_back(edge);
        }
    };
    // Fix the offset of y-vertices before constructing any edges.
    for (auto [x, y] : toggles) {
        xs.try_emplace(x, (int)xs.size());
        ys.try_emplace(y, (int)ys.size());
    }
    int nx = (int)xs.size();
    for (int i = 0; i < q; ++i) {
        auto [x, y] = toggles[i];
        std::pair<int, int> edge{xs.at(x), nx + ys.at(y)};
        auto [it, inserted] = start.try_emplace(edge, i);
        if (!inserted) {
            cover(it->second, i, edge);
            start.erase(it);
        }
    }
    for (auto [edge, l] : start) cover(l, q, edge);

    ClosureDSU dsu(nx, (int)ys.size());
    std::vector<long long> answer(q);
    auto dfs = [&](auto&& self, int node) -> void {
        std::size_t snapshot = dsu.history.size();
        for (auto [u, v] : tree[node]) dsu.merge(u, v);
        if (node < base) {
            self(self, 2 * node);
            self(self, 2 * node + 1);
        } else if (node - base < q) {
            answer[node - base] = dsu.total;
        }
        dsu.restore(snapshot);
    };
    dfs(dfs, 1);
    return answer;
}
}  // namespace cplib
