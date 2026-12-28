// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HUNGARIAN_ASSIGNMENT_HPP
#define CP_PRINT_HUNGARIAN_ASSIGNMENT_HPP
#include "graphs/assignment_matching.hpp"

namespace cp {
template<class Cost>
class BasicIncrementalHungarianAssignment {
    using Row = std::vector<Cost>;
    std::vector<Row> costs;
    detail::AssignmentSearch<Cost> state;

public:
    struct Result { Row row_potential,column_potential; Indices column_for_row; };

    explicit BasicIncrementalHungarianAssignment(std::size_t n) : state(n) {}

    void add_row(Row row) {
        costs.push_back(std::move(row));
        state.extend(costs);
    }

    Result result() const {
        Row dual;
        for (std::size_t r = 0; r < state.match.size(); ++r) {
            auto c = state.match[r];
            dual.push_back(costs[r][c]-state.price[c]);
        }
        return {std::move(dual),state.price,state.match};
    }
};
} // namespace cp
#endif
