#pragma once
#include <functional>
#include <queue>
#include <utility>
#include <vector>

class RangeGraph {
    struct Edge { int to, weight; };
    std::vector<std::vector<Edge>> graph;
    std::vector<int> up, down;
    int n, next;

    void build(int p, int l, int r) {
        if (r - l == 1) {
            up[p] = down[p] = l;
            return;
        }
        up[p] = next++;
        down[p] = next++;
        int m = l + (r - l) / 2;
        build(2*p, l, m);
        build(2*p+1, m, r);
        for (int child : {2*p, 2*p+1}) {
            edge(up[child], up[p], 0);
            edge(down[p], down[child], 0);
        }
    }

    template<class Add>
    void cover(int p, int l, int r, int a, int b, const Add& add) {
        if (r <= a || b <= l) return;
        if (a <= l && r <= b) {
            add(p);
            return;
        }
        int m = l + (r - l) / 2;
        cover(2*p, l, m, a, b, add);
        cover(2*p+1, m, r, a, b, add);
    }

public:
    explicit RangeGraph(int n)
        : graph(3*n-2), up(4*n), down(4*n), n(n), next(n) {
        build(1, 0, n);
    }

    void edge(int u, int v, int w) { graph[u].push_back({v, w}); }

    void to_range(int u, int l, int r, int w) {
        cover(1, 0, n, l, r, [&](int p) { edge(u, down[p], w); });
    }
    void from_range(int l, int r, int v, int w) {
        cover(1, 0, n, l, r, [&](int p) { edge(up[p], v, w); });
    }
    void range_to_range(int l, int r, int a, int b, int w) {
        int gateway = int(graph.size());
        graph.emplace_back();
        from_range(l, r, gateway, w);
        to_range(gateway, a, b, 0);
    }

    std::vector<long long> distances(int source) const {
        constexpr long long INF = 1LL << 60;
        using Entry = std::pair<long long,int>;
        std::vector<long long> dist(graph.size(), INF);
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> queue;
        dist[source] = 0;
        queue.push({0, source});
        while (!queue.empty()) {
            auto [d,u] = queue.top();
            queue.pop();
            if (d != dist[u]) continue;
            for (auto [v,w] : graph[u]) {
                if (d + w >= dist[v]) continue;
                dist[v] = d + w;
                queue.push({dist[v], v});
            }
        }
        dist.resize(n);
        for (long long& d : dist)
            if (d == INF) d = -1;
        return dist;
    }
};
