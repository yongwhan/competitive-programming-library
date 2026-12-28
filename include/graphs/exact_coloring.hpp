// SPDX-License-Identifier: MIT
#ifndef CP_EXACT_COLORING_HPP
#define CP_EXACT_COLORING_HPP

#include <cassert>
#include <cstddef>
#include <vector>

#include "graphs/unweighted_graph.hpp"

namespace cp {

struct ExactColoring {
    int count;
    std::vector<int> colors;
};

// Exponential subset DP for a simple graph of at most 16 vertices.
inline ExactColoring minimum_graph_coloring(const AdjacencyList& graph) {
    const auto n = graph.size();
    assert(n <= 16);
    const auto states = std::size_t{1} << n;
    std::vector<std::size_t> neighbor_mask(n), bit_index(states);
    for (std::size_t v = 0; v < n; ++v) {
        bit_index[std::size_t{1} << v] = v;
        for (auto to : graph[v]) neighbor_mask[v] |= std::size_t{1} << to;
    }
    std::vector<bool> independent(states);
    std::vector<int> best(states, static_cast<int>(n));
    std::vector<std::size_t> chosen(states);
    independent[0] = true;
    best[0] = 0;
    for (std::size_t mask = 1; mask < states; ++mask) {
        const auto first = mask & (0 - mask);
        const auto rest = mask ^ first;
        independent[mask] = independent[rest] && (rest & neighbor_mask[bit_index[first]]) == 0;
        if (independent[mask]) {
            best[mask] = 1;
            chosen[mask] = mask;
            continue;
        }
        best[mask] = best[rest] + 1;
        chosen[mask] = first;
        const auto candidates = rest & ~neighbor_mask[bit_index[first]];
        for (auto subset = candidates; subset != 0; subset = (subset - 1) & candidates) {
            if (independent[subset] && 1 + best[rest ^ subset] < best[mask]) {
                best[mask] = 1 + best[rest ^ subset];
                chosen[mask] = first | subset;
                if (best[mask] == 2) break;
            }
        }
    }
    ExactColoring result{best.back(), std::vector<int>(n)};
    int color = 0;
    for (auto mask = states - 1; mask != 0; mask ^= chosen[mask]) {
        ++color;
        for (auto group = chosen[mask]; group != 0; group &= group - 1) {
            result.colors[bit_index[group & (0 - group)]] = color;
        }
    }
    return result;
}

}  // namespace cp
#endif
