// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_TWO_SAT_HPP
#define CP_PRINT_TWO_SAT_HPP
#include "../notation.hpp"
#include <cstddef>
#include <optional>
#include <vector>
#include "graphs/strongly_connected_components.hpp"

namespace cp {
using Flags = std::vector<bool>;
using std::optional;
using std::size_t;
using std::vector;

class TwoSat {
    AdjacencyList graph;

public:
    struct Literal {
        size_t variable;
        bool value = true;
        Literal operator!() const { return {variable, !value}; }
        size_t id() const { return 2 * variable + !value; }
    };

    explicit TwoSat(size_t n) : graph(2*n) {}
    void add_clause(Literal a, Literal b) {
        graph[(!a).id()].push_back(b.id());
        graph[(!b).id()].push_back(a.id());
    }

    void force(Literal a) { add_clause(a, a); }

    optional<Flags> solve() const {
        auto ids = strongly_connected_components(graph).component;
        Flags values(graph.size() / 2);
        CP_FOR(i,values.size()) {
            if (ids[2*i] == ids[2*i+1]) return std::nullopt;
            values[i] = ids[2*i] > ids[2*i+1];
        }
        return values;
    }
};
} // namespace cp
#endif
