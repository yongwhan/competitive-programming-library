// SPDX-License-Identifier: MIT
#ifndef CP_TWO_SAT_HPP
#define CP_TWO_SAT_HPP

#include "graphs/strongly_connected_components.hpp"

#include <cassert>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

namespace cp {

class TwoSat {
public:
    struct Literal {
        std::size_t variable;
        bool value = true;

        Literal operator!() const { return {variable, !value}; }
    };

    // A literal is true when its variable equals its value.
    explicit TwoSat(std::size_t variables) : graph_(literal_count(variables)) {}

    void add_clause(Literal first, Literal second) {
        const auto a = index(first);
        const auto b = index(second);
        graph_[a ^ 1].push_back(b);
        try {
            graph_[b ^ 1].push_back(a);
        } catch (...) {
            graph_[a ^ 1].pop_back();
            throw;
        }
    }

    void force(Literal literal) { add_clause(literal, literal); }

    std::optional<std::vector<bool>> solve() const {
        const auto components = strongly_connected_components(graph_);
        std::vector<bool> assignment(graph_.size() / 2);
        for (std::size_t variable = 0; variable < assignment.size(); ++variable) {
            const auto positive = components.component[2 * variable];
            const auto negative = components.component[2 * variable + 1];
            if (positive == negative) {
                return std::nullopt;
            }
            // SCC IDs increase along the condensation DAG.
            assignment[variable] = positive > negative;
        }
        return assignment;
    }

private:
    static std::size_t literal_count(std::size_t variables) {
        if (variables > AdjacencyList{}.max_size() / 2) {
            throw std::length_error("too many 2-SAT variables");
        }
        return 2 * variables;
    }

    std::size_t index(Literal literal) const {
        assert(literal.variable < graph_.size() / 2);
        return 2 * literal.variable + (literal.value ? 0 : 1);
    }

    AdjacencyList graph_;
};

}  // namespace cp
#endif
