// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HUNGARIAN_ASSIGNMENT_HPP
#define CP_PRINT_HUNGARIAN_ASSIGNMENT_HPP
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using std::move;
using std::size_t;
using std::vector;

template<class Cost>
class BasicIncrementalHungarianAssignment {
    using Row = vector<Cost>;
    using Id = size_t;
    using Ids = vector<Id>;
    vector<Row> costs;
    Row price;
    Ids owner, match;

public:
    struct Result { Row row_potential,column_potential; Ids column_for_row; };

    explicit BasicIncrementalHungarianAssignment(Id columns)
        : price(columns), owner(columns,columns) {}

    void add_row(Row row) {
        Id n = price.size(), source = costs.size(), c;
        costs.push_back(move(row));
        match.push_back(n);
        Row d = costs.back();
        Ids from(n,source);
        vector<bool> used(n);
        for (Id j = 0; j < n; ++j) d[j] -= price[j];
        for (;;) {
            c = n;
            for (Id j = 0; j < n; ++j)
                if (!used[j] && (c == n || d[j] < d[c])) c = j;
            Id r = owner[c];
            if (r == n) break;
            used[c] = true;
            // A matched edge has zero reduced cost. Eliminate its row potential.
            auto base = d[c]+price[c]-costs[r][c];
            for (Id j = 0; j < n; ++j) if (!used[j]) {
                auto next = base+costs[r][j]-price[j];
                if (next < d[j]) { d[j] = next; from[j] = r; }
            }
        }
        for (Id j = 0; j < n; ++j) if (used[j]) price[j] += d[j]-d[c];
        while (c != n) {
            Id r = owner[c] = from[c];
            c = std::exchange(match[r],c);
        }
    }

    Result result() const {
        Row dual;
        for (Id r = 0; r < match.size(); ++r) dual.push_back(costs[r][match[r]]-price[match[r]]);
        return {move(dual),price,match};
    }
};
} // namespace cp
#endif
