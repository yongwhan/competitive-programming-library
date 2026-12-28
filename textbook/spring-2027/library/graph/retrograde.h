#pragma once
#include <vector>

namespace cplib {
enum class Outcome { draw, win, lose };

// Outdegree counts legal moves, including parallel moves. The visitor
// must enumerate the tails of all incoming edges once per edge.
template <class VisitPredecessors>
std::vector<Outcome> retrograde(std::vector<int> remaining,
                               VisitPredecessors visit) {
    int n = (int)remaining.size();
    std::vector<Outcome> outcome(n, Outcome::draw);
    std::vector<int> queue;
    for (int v = 0; v < n; ++v)
        if (remaining[v] == 0) {
            outcome[v] = Outcome::lose;
            queue.push_back(v);
        }
    for (std::size_t i = 0; i < queue.size(); ++i) {
        int v = queue[i];
        visit(v, [&](int u) {
            if (outcome[u] != Outcome::draw) return;
            if (outcome[v] == Outcome::lose) {
                outcome[u] = Outcome::win;
                queue.push_back(u);
            } else if (--remaining[u] == 0) {
                outcome[u] = Outcome::lose;
                queue.push_back(u);
            }
        });
    }
    return outcome;
}
}  // namespace cplib
