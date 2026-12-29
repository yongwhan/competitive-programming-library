#pragma once
#include <algorithm>
#include <map>
#include <utility>
#include <vector>

class RollbackParity {
    // A negative parent stores the root's negated component size.
    std::vector<int> parent, parity;
    struct Change { int child, child_size, root_size; };
    std::vector<Change> history;
    int conflicts = 0;

    std::pair<int,int> find(int x) const {
        int delta = 0;
        while (parent[x] >= 0) {
            delta ^= parity[x];
            x = parent[x];
        }
        return {x, delta};
    }

public:
    explicit RollbackParity(int n) : parent(n,-1), parity(n,0) {}

    int snapshot() const { return int(history.size()); }
    bool bipartite() const { return conflicts == 0; }

    void add_edge(int u, int v) {
        auto [a,x] = find(u);
        auto [b,y] = find(v);
        if (a == b) {
            if (x == y) {
                ++conflicts;
                history.push_back({-1,0,0});
            }
            return;
        }
        if (parent[a] > parent[b]) std::swap(a,b);
        history.push_back({b,parent[b],parent[a]});
        parity[b] = x ^ y ^ 1;
        parent[a] += parent[b];
        parent[b] = a;
    }

    void restore(int before) {
        while (snapshot() > before) {
            auto [b,old_child,old_root] = history.back();
            history.pop_back();
            if (b == -1) {
                --conflicts;
            } else {
                parent[parent[b]] = old_root;
                parent[b] = old_child;
                parity[b] = 0;
            }
        }
    }
};

// Initially empty. Toggle one undirected edge per operation.
inline std::vector<bool> toggle_bipartite(
    int n, const std::vector<std::pair<int,int>>& toggles) {
    int q = int(toggles.size());
    if (!q) return {};
    using Edge = std::pair<int,int>;
    int base = 1;
    while (base < q) base *= 2;
    std::vector<std::vector<Edge>> cover(2*base);
    auto schedule = [&](int l, int r, Edge edge) {
        for (l += base, r += base; l < r; l /= 2, r /= 2) {
            if (l % 2) cover[l++].push_back(edge);
            if (r % 2) cover[--r].push_back(edge);
        }
    };
    std::map<Edge,int> active;
    for (int t = 0; t < q; ++t) {
        auto [u,v] = toggles[t];
        if (u > v) std::swap(u,v);
        auto [it,inserted] = active.emplace(Edge{u,v},t);
        if (!inserted) {
            schedule(it->second,t,it->first);
            active.erase(it);
        }
    }
    for (const auto& [edge,start] : active) schedule(start,q,edge);

    RollbackParity dsu(n);
    std::vector<bool> answer(q);
    auto visit = [&](auto&& self, int p) -> void {
        int before = dsu.snapshot();
        for (auto [u,v] : cover[p]) dsu.add_edge(u,v);
        if (p >= base) {
            if (p-base < q) answer[p-base] = dsu.bipartite();
        } else {
            self(self,2*p);
            self(self,2*p+1);
        }
        dsu.restore(before);
    };
    visit(visit,1);
    return answer;
}
