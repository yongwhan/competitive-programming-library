// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HUNGARIAN_ASSIGNMENT_HPP
#define CP_PRINT_HUNGARIAN_ASSIGNMENT_HPP
#include <cstddef>
#include <limits>
#include <utility>
#include <vector>

namespace cp {
// Complete rectangular minimum-cost assignment, rows <= columns.
template<class Cost>
class BasicIncrementalHungarianAssignment {
    using Index = std::size_t;
    std::vector<std::vector<Cost>> costs;
    std::vector<Cost> row_dual{0}, column_dual;
    std::vector<Index> row_at;
public:
    struct Result {
        std::vector<Cost> row_potential, column_potential;
        std::vector<Index> column_for_row;
    };

    explicit BasicIncrementalHungarianAssignment(Index columns)
        : column_dual(columns+1), row_at(columns+1) {}

    void add_row(std::vector<Cost> row) {
        costs.push_back(std::move(row));
        row_dual.push_back(0);
        row_at[0] = costs.size();
        Index width = row_at.size(), column = 0;
        std::vector<Cost> slack(width, std::numeric_limits<Cost>::max());
        std::vector<Index> predecessor(width);
        std::vector<bool> used(width);
        do {
            used[column] = true;
            Index active = row_at[column], next = 0;
            for (Index j = 1; j < width; ++j) if (!used[j]) {
                auto reduced = costs[active-1][j-1]-row_dual[active]-column_dual[j];
                if (reduced < slack[j]) {
                    slack[j] = reduced;
                    predecessor[j] = column;
                }
                if (!next || slack[j] < slack[next]) next = j;
            }
            Cost delta = slack[next];
            for (Index j = 0; j < width; ++j) {
                if (used[j]) { row_dual[row_at[j]] += delta; column_dual[j] -= delta; }
                else slack[j] -= delta;
            }
            column = next;
        } while (row_at[column]);
        // Flip the alternating path back to the new row at column zero.
        while (column) {
            auto previous = predecessor[column];
            row_at[column] = row_at[previous];
            column = previous;
        }
    }

    Result result() const {
        Result out{{row_dual.begin()+1, row_dual.end()},
                   {column_dual.begin()+1, column_dual.end()},
                   std::vector<Index>(costs.size())};
        for (Index j = 1; j < row_at.size(); ++j) {
            if (row_at[j]) out.column_for_row[row_at[j]-1] = j-1;
        }
        return out;
    }
};
} // namespace cp
#endif
