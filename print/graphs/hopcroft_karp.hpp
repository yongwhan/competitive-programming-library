// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HOPCROFT_KARP_HPP
#define CP_PRINT_HOPCROFT_KARP_HPP
#include "../notation.hpp"
#include <cstddef>
#include <utility>
#include <vector>
#include "graphs/bipartite_right_matching.hpp"

namespace cp {
using Indices = std::vector<std::size_t>;
using std::size_t;
using std::vector;
using AdjacencyList = std::vector<std::vector<std::size_t>>;

struct BipartiteMatching {
    Indices left_to_right, right_to_left;
    size_t size;
};

inline BipartiteMatching hopcroft_karp(const AdjacencyList& g, size_t right_count) {
    auto [count,right] = bipartite_right_matching(g,right_count);
    Indices left(g.size(),right_count);
    CP_FOR(v,right_count) if (right[v] < g.size()) left[right[v]] = v;
    return {std::move(left),std::move(right),count};
}
} // namespace cp
#endif
