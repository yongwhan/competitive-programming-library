#pragma once
#include "dinic.h"
#include <utility>
#include <vector>

struct BipartiteCertificate {
    std::vector<std::pair<int, int>> matching;
    std::vector<char> leftCover, rightCover;
    std::vector<char> hallSet, hallNeighbors;
};

// Endpoints use separate zero-based indices for the two sides.
inline BipartiteCertificate certifyBipartiteMatching(
    int left, int right, const std::vector<std::pair<int, int>>& edges
) {
    int source = left + right, sink = source + 1;
    Dinic flow(sink + 1);
    for (int u = 0; u < left; ++u) flow.addEdge(source, u, 1);
    for (int v = 0; v < right; ++v) flow.addEdge(left + v, sink, 1);

    std::vector<int> id;
    id.reserve(edges.size());
    for (auto [u, v] : edges) id.push_back(flow.addEdge(u, left + v, 1));

    flow.maxflow(source, sink);
    // The final failed BFS leaves all residual reachability in level.
    BipartiteCertificate answer;
    for (std::size_t i = 0; i < edges.size(); ++i)
        if (flow.es[id[i]].cap == 0) answer.matching.push_back(edges[i]);

    answer.leftCover.resize(left);
    answer.rightCover.resize(right);
    answer.hallSet.resize(left);
    answer.hallNeighbors.resize(right);
    for (int u = 0; u < left; ++u) {
        answer.hallSet[u] = flow.level[u] >= 0;
        answer.leftCover[u] = !answer.hallSet[u];
    }
    for (int v = 0; v < right; ++v) {
        answer.hallNeighbors[v] = flow.level[left + v] >= 0;
        answer.rightCover[v] = answer.hallNeighbors[v];
    }
    return answer;
}
