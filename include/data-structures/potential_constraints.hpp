// SPDX-License-Identifier: MIT
#ifndef CP_POTENTIAL_CONSTRAINTS_HPP
#define CP_POTENTIAL_CONSTRAINTS_HPP

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "data-structures/disjoint_set.hpp"

namespace cp {

template<class Value>
struct PotentialQuery {
    std::size_t u, v;
    std::optional<Value> constraint;
};

// A constraint requests potential[u] = potential[v] * constraint.
// A query without a constraint requests inverse(potential[v]) * potential[u].
template<class Value, class Multiply, class Inverse, class Accept, class Report>
void process_potential_queries(std::size_t n, const std::vector<PotentialQuery<Value>>& queries,
                               const Value& identity, Multiply multiply, Inverse inverse,
                               Accept accept, Report report) {
    std::vector<std::vector<std::pair<std::size_t, Value>>> forest(n);
    DisjointSet spanning(n);
    for (const auto& [u, v, constraint] : queries) {
        // Constraints connecting different components are always consistent.
        if (constraint && spanning.unite(u, v)) {
            forest[v].emplace_back(u, *constraint);
            forest[u].emplace_back(v, inverse(*constraint));
        }
    }

    std::vector<Value> potential(n, identity);
    std::vector<bool> seen(n);
    std::vector<std::size_t> queue;
    for (std::size_t root = 0; root < n; ++root) {
        if (seen[root]) continue;
        seen[root] = true;
        queue.assign(1, root);
        for (std::size_t i = 0; i < queue.size(); ++i) {
            const auto from = queue[i];
            for (const auto& [to, multiplier] : forest[from]) {
                if (seen[to]) continue;
                seen[to] = true;
                potential[to] = multiply(potential[from], multiplier);
                queue.push_back(to);
            }
        }
    }

    // Replay to expose only the connections established by this point in time.
    DisjointSet known(n);
    for (const auto& [u, v, constraint] : queries) {
        if (constraint) {
            accept(known.unite(u, v) || multiply(inverse(potential[v]), potential[u]) == *constraint);
        } else if (known.connected(u, v)) {
            report(std::optional<Value>{multiply(inverse(potential[v]), potential[u])});
        } else {
            report(std::optional<Value>{});
        }
    }
}

}  // namespace cp
#endif
