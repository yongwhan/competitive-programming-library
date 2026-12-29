// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_BIPARTITE_RIGHT_MATCHING_HPP
#define CP_PRINT_BIPARTITE_RIGHT_MATCHING_HPP
#include "../notation.hpp"
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using AdjacencyList = std::vector<std::vector<std::size_t>>;
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::pair;
using std::vector;
using std::swap;

inline pair<size_t,Indices>
bipartite_right_matching(const AdjacencyList& g, int m) {
    int n=g.size(), count=0;
    vector<int> l(n,m), d(n+1), it(n), q, path;
    Indices r(m,n);
    for (;;) {
        q.clear();
        REP(u,n) {
            d[u]=n+1;
            it[u]=0;
            if (l[u]==m) d[u]=0, q.push_back(u);
        }
        d[n]=n+1;
        for (size_t i=0;i<q.size();++i) {
            int u=q[i];
            if (d[u]>=d[n]) break;
            for (int v:g[u]) if (d[r[v]]==n+1) {
                d[r[v]]=d[u]+1;
                if (r[v]!=n) q.push_back(r[v]);
            }
        }
        if (d[n]==n+1) return {count,std::move(r)};
        REP(s,n) if (l[s]==m && d[s]==0) {
            path.push_back(s);
            while (!path.empty()) {
                int u=path.back();
                if (d[u]>=d[n] || it[u]==int(g[u].size())) {
                    d[u]=n+1;
                    path.pop_back();
                    continue;
                }
                int v=g[u][it[u]++];
                if (d[r[v]]!=d[u]+1) continue;
                if (r[v]!=n) {
                    path.push_back(r[v]);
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
