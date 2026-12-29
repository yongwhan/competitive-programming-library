// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HOPCROFT_KARP_HPP
#define CP_PRINT_HOPCROFT_KARP_HPP
#include "../notation.hpp"
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::vector;
using std::swap;
using AdjacencyList = std::vector<std::vector<std::size_t>>;

struct BipartiteMatching {
    Indices left_to_right, right_to_left;
    size_t size;
};

inline BipartiteMatching hopcroft_karp(const AdjacencyList& g, size_t right_count) {
    int n = g.size();
    size_t count = 0;
    vector<int> d(n+1), it(n), q, path;
    Indices l(n,right_count), r(right_count,n);
    for (;;) {
        q.clear();
        REP(u,n) {
            d[u]=n+1;
            it[u]=0;
            if (l[u]==right_count) d[u]=0, q.push_back(u);
        }
        d[n]=n+1;
        for (size_t i=0;i<q.size();++i) {
            int u=q[i];
            if (d[u]>=d[n]) break;
            for (auto v : g[u]) {
                int w = r[v];
                if (d[w] != n+1) continue;
                d[w] = d[u]+1;
                if (w != n) q.push_back(w);
            }
        }
        if (d[n] == n+1) return {std::move(l),std::move(r),count};
        REP(s,n) if (l[s]==right_count && d[s]==0) {
            path.push_back(s);
            while (!path.empty()) {
                int u=path.back();
                if (d[u]>=d[n] || it[u]==int(g[u].size())) {
                    d[u]=n+1;
                    path.pop_back();
                    continue;
                }
                auto v = g[u][it[u]++];
                int w = r[v];
                if (d[w] != d[u]+1) continue;
                if (w != n) {
                    path.push_back(w);
                    continue;
                }
                while (!path.empty()) {
                    u=path.back();
                    path.pop_back();
                    r[v]=u;
                    swap(v,l[u]);
                }
                ++count;
            }
        }
    }
}
} // namespace cp
#endif
