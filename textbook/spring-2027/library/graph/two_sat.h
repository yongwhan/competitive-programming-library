#pragma once
#include <vector>

#include "scc.h"

// 2-SAT via implication graph + Tarjan SCC. O(V + E).
// Variables 0..n-1. A literal is (variable, negated?).
// solve() returns satisfiability; on success, values[v] holds an assignment.
struct TwoSat {
    int n;
    SCC scc;
    std::vector<int> values;  // filled by solve() when satisfiable

    explicit TwoSat(int n_) : n(n_), scc(2 * n_) {}

    // Node of literal: 2v = "v is true", 2v + 1 = "v is false".
    static int node(int v, bool neg) { return 2 * v + (neg ? 1 : 0); }

    // Clause (a-literal OR b-literal); na/nb mark negated literals.
    void addClause(int a, bool na, int b, bool nb) {
        scc.addEdge(node(a, !na), node(b, nb));  // ~la -> lb
        scc.addEdge(node(b, !nb), node(a, na));  // ~lb -> la
    }

    // Force literal (v, neg) to be true.
    void addUnit(int v, bool neg) { addClause(v, neg, v, neg); }

    // Call once. Returns false iff unsatisfiable.
    bool solve() {
        scc.run();
        values.assign(n, 0);
        for (int i = 0; i < n; ++i) {
            if (scc.comp[2 * i] == scc.comp[2 * i + 1]) return false;
            // Tarjan ids are reverse-topological, so the smaller comp id is
            // closer to a sink; make that literal true.
            values[i] = scc.comp[2 * i] < scc.comp[2 * i + 1];
        }
        return true;
    }
};
