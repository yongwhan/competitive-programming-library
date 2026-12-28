// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_DIRECTED_ARBORESCENCE_HPP
#define CP_PRINT_DIRECTED_ARBORESCENCE_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using Ints = std::vector<int>;
using std::exchange;
using std::int64_t;
using std::optional;
using std::size_t;
using std::swap;
using std::vector;

struct ArborescenceEdge { size_t from,to; int64_t weight; };

inline optional<Indices> minimum_arborescence(
    size_t n, size_t root, const vector<ArborescenceEdge>& edges) {
    struct Heap {
        struct Node { int64_t w,lazy; int l,r; };
        vector<Node> a;
        void lower(int u, int64_t d) {
            if (u) { a[u].w -= d; a[u].lazy += d; }
        }
        void push(int u) {
            auto& x = a[u];
            lower(x.l,x.lazy);
            lower(x.r,x.lazy);
            x.lazy = 0;
        }
        int meld(int u, int v) {
            int root, *out = &root;
            while (u && v) {
                if (a[u].w > a[v].w) swap(u,v);
                push(u);
                auto& x = a[u];
                *out = u;
                out = &x.l;
                u = exchange(x.r,x.l);
            }
            *out = u|v;
            return root;
        }
        int pop(int u) {
            push(u);
            return meld(a[u].l,a[u].r);
        }
    } h{vector<Heap::Node>(edges.size()+1)};
    vector<Indices> cycles;
    Ints heap(2*n), seen(2*n,-1), take(2*n);
    Indices parent(2*n), size(2*n,1), start(2*n), path;
    std::iota(CP_ALL(parent),size_t{0});
    auto find = [&](size_t u) {
        while (u != parent[u]) u = parent[u] = parent[parent[u]];
        return u;
    };
    CP_FOR(i,edges.size()) {
        auto e = edges[i];
        if (e.to == root) continue;
        h.a[i+1].w = e.weight;
        heap[e.to] = h.meld(heap[e.to],i+1);
    }
    seen[root] = root;
    CP_FOR(s,int(n)) {
        path.clear();
        for (auto u = find(s); seen[u] < 0;) {
            auto& q = heap[u];
            int e;
            size_t v;
            do {
                if (!q) return {};
                e = q;
                q = h.pop(q);
                v = find(edges[e-1].from);
            } while (v == u);
            seen[u] = s;
            take[u] = e;
            path.push_back(u);
            h.lower(q,h.a[e].w);
            if (seen[v] != s) { u = v; continue; }

            auto merged = n+cycles.size();
            auto& children = cycles.emplace_back();
            size[merged] = 0;
            size_t x;
            do {
                x = path.back();
                path.pop_back();
                children.push_back(x);
                heap[merged] = h.meld(heap[merged],heap[x]);
                size[merged] += size[x];
                parent[x] = merged;
            } while (x != v);
            u = merged;
        }
    }

    // Each contracted component occupies a contiguous interval of original vertices.
    for (auto i = cycles.size(); i--;) {
        auto l = start[n+i];
        for (auto u : cycles[i]) {
            start[u] = l;
            l += size[u];
        }
    }
    for (auto i = cycles.size(); i--;) {
        int e = take[n+i];
        auto v = start[edges[e-1].to];
        // The unsigned offset also excludes vertices before the interval.
        for (auto u : cycles[i]) if (v-start[u] < size[u]) take[u] = e;
    }
    Indices answer(n,edges.size());
    CP_FOR(v,n) if (take[v]) answer[v] = take[v]-1;
    return answer;
}
} // namespace cp
#endif
