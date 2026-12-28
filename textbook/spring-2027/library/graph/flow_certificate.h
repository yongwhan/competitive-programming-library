#pragma once
#include "dinic.h"
#include <cstddef>

struct FlowArc {
    int from, to;
    long long capacity;
};
struct FlowCertificate {
    long long value;
    std::vector<long long> flow; // In the original input order.
    std::vector<char> sourceSide;
};

// Preconditions: valid endpoints, nonnegative capacities, distinct s,t.
// The maximum flow must fit in long long.
inline FlowCertificate certifiedFlow(int n, int s, int t,
                                     const std::vector<FlowArc>& arcs) {
    Dinic d(n);
    std::vector<int> ids;
    for (auto [u, v, c] : arcs) ids.push_back(d.addEdge(u, v, c));
    FlowCertificate result{d.maxflow(s, t), {}, std::vector<char>(n)};
    d.bfs(s, t);
    for (int u = 0; u < n; ++u) result.sourceSide[u] = d.level[u] >= 0;
    for (int i = 0; i < (int)arcs.size(); ++i)
        result.flow.push_back(arcs[i].capacity - d.es[ids[i]].cap);
    return result;
}

// Same input preconditions. The certificate itself may be incorrect.
inline bool verifyFlow(int n, int s, int t,
                       const std::vector<FlowArc>& arcs,
                       const FlowCertificate& cert) {
    if (cert.flow.size() != arcs.size() || cert.sourceSide.size() != std::size_t(n))
        return false;
    if (!cert.sourceSide[s] || cert.sourceSide[t] || cert.value < 0)
        return false;
    std::vector<__int128> net(n);
    __int128 cut = 0;
    for (int i = 0; i < (int)arcs.size(); ++i) {
        auto [u, v, c] = arcs[i];
        long long f = cert.flow[i];
        if (f < 0 || f > c) return false;
        net[u] += f;
        net[v] -= f;
        if (cert.sourceSide[u] && !cert.sourceSide[v]) cut += c;
    }
    for (int u = 0; u < n; ++u) {
        __int128 required = u == s ? cert.value : u == t ? -cert.value : 0;
        if (net[u] != required) return false;
    }
    return cut == cert.value;
}
