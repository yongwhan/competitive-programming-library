// SPDX-License-Identifier: MIT
#ifndef CP_RANDOM_WALK_OCCUPANCY_HPP
#define CP_RANDOM_WALK_OCCUPANCY_HPP

#include <cassert>
#include <cstddef>
#include <vector>

namespace cp {

// One independent robot starts at each vertex and follows an outgoing edge
// chosen uniformly each step. All adjacency lists must be nonempty.
inline long double expected_empty_after_walks(const std::vector<std::vector<int>>& neighbors, int steps) {
    const auto cells = neighbors.size();
    std::vector<long double> empty(cells, 1);
    for (std::size_t robot = 0; robot < cells; ++robot) {
        std::vector<long double> probabilities(cells), next(cells);
        probabilities[robot] = 1;
        for (int step = 0; step < steps; ++step) {
            for (std::size_t i = 0; i < cells; ++i) {
                assert(!neighbors[i].empty());
                const auto share = probabilities[i] / neighbors[i].size();
                for (int j : neighbors[i]) next[j] += share;
            }
            probabilities.swap(next);
            for (auto& value : next) value = 0;
        }
        for (std::size_t i = 0; i < cells; ++i) empty[i] *= 1 - probabilities[i];
    }
    long double answer = 0;
    for (auto p : empty) answer += p;
    return answer;
}

}  // namespace cp
#endif
