// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SOLVE_TWO_SAT_HPP
#define CP_PRINT_SOLVE_TWO_SAT_HPP
#include "../notation.hpp"
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>
#include "graphs/strongly_connected_components.hpp"

namespace cp {
using Flags = std::vector<bool>;
using std::optional;
using std::pair;
using std::size_t;
using std::vector;

// The literal 2*v is x[v], and 2*v+1 is its negation.
inline optional<Flags> solve_two_sat(size_t n, const vector<pair<size_t,size_t>>& clauses) {
    AdjacencyList graph(2*n);
    for (auto [a,b] : clauses) {
        graph[a^1].push_back(b);
        graph[b^1].push_back(a);
    }
    auto ids = strongly_connected_components(graph).component;
    Flags answer(n);
    REP(i,n) {
        auto a = ids[2*i], b = ids[2*i+1];
        if (a == b) return {};
        answer[i] = a > b;
    }
    return answer;
}
} // namespace cp
#endif
