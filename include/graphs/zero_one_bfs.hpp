// SPDX-License-Identifier: MIT
#ifndef CP_ZERO_ONE_BFS_HPP
#define CP_ZERO_ONE_BFS_HPP

#include <cassert>
#include <cstddef>
#include <deque>
#include <limits>
#include <utility>
#include <vector>

namespace cp {

inline constexpr auto zero_one_unreachable = std::numeric_limits<std::size_t>::max();

// visit_edges(u, emit) calls emit(v, weight) for each outgoing edge.
template<class VisitEdges>
std::vector<std::size_t> zero_one_bfs(std::size_t count, std::size_t source, VisitEdges visit_edges) {
    assert(source < count);
    std::vector<std::size_t> distances(count, zero_one_unreachable);
    std::deque<std::pair<std::size_t, std::size_t>> ready;
    distances[source] = 0;
    ready.emplace_front(source, 0);
    while (!ready.empty()) {
        const auto vertex = ready.front().first;
        const auto distance = ready.front().second;
        ready.pop_front();
        if (distances[vertex] != distance) {
            continue;
        }
        visit_edges(vertex, [&](std::size_t to, std::size_t weight) {
            assert(to < count && weight <= 1);
            const auto next = distance + weight;
            if (next >= distances[to]) {
                return;
            }
            distances[to] = next;
            if (weight == 0) {
                ready.emplace_front(to, next);
            } else {
                ready.emplace_back(to, next);
            }
        });
    }
    return distances;
}

}  // namespace cp
#endif
