// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HUNGARIAN_ASSIGNMENT_HPP
#define CP_PRINT_HUNGARIAN_ASSIGNMENT_HPP
#include "../notation.hpp"
#include <cstddef>
#include <utility>
#include <vector>

namespace cp {
using Indices = std::vector<std::size_t>;
using Flags = std::vector<bool>;
using std::exchange;
using std::size_t;
using std::vector;

namespace detail {
template<class T>
struct AssignmentSearch {
    vector<T> price;
    Indices owner, match;
    T total{};

    explicit AssignmentSearch(size_t n) : price(n),owner(n,n) {}

    void extend(const vector<vector<T>>& a) {
        auto n = price.size(), source = match.size(), c = n;
        match.push_back(n);
        vector<T> d(n);
        Indices from(n);
        Flags used(n);
        auto r = source;
        T base{};
        for (;;) {
            c = n;
            CP_FOR(j,n) if (!used[j]) {
                auto next = base+a[r][j]-price[j];
                if (r == source || next < d[j]) { d[j] = next; from[j] = r; }
                if (c == n || d[j] < d[c]) c = j;
            }
            r = owner[c];
            if (r == n) break;
            used[c] = true;
            // A matched edge has zero reduced cost. Eliminate its row potential.
            base = d[c]+price[c]-a[r][c];
        }
        CP_FOR(j,n) if (used[j]) price[j] += d[j]-d[c];
        total += d[c];
        while (c != n) {
            auto r = owner[c] = from[c];
            c = exchange(match[r],c);
        }
    }
};
} // namespace detail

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
