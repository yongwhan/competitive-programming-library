// SPDX-License-Identifier: MIT
#ifndef CP_HOPCROFT_KARP_HPP
#define CP_HOPCROFT_KARP_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <vector>

#include "graphs/unweighted_graph.hpp"

namespace cp {

struct BipartiteMatching {
    // An unmatched vertex stores the size of the opposite partition.
    std::vector<std::size_t> left_to_right;
    std::vector<std::size_t> right_to_left;
    std::size_t size = 0;
};

// adjacency[left] contains its right-side neighbors.
inline BipartiteMatching hopcroft_karp(const AdjacencyList& adjacency, std::size_t right_count) {
    const auto left_count = adjacency.size();
    BipartiteMatching result{
        std::vector<std::size_t>(left_count, right_count),
        std::vector<std::size_t>(right_count, left_count)};
    const auto infinity = left_count + 1;
    std::vector<std::size_t> distance(left_count), next_edge(left_count), queue, path;
    queue.reserve(left_count);
    path.reserve(left_count);

    while (true) {
        std::fill(distance.begin(), distance.end(), infinity);
        queue.clear();
        for (std::size_t left = 0; left < left_count; ++left) {
            if (result.left_to_right[left] == right_count) {
                distance[left] = 0;
                queue.push_back(left);
            }
        }
        auto shortest = infinity;
        for (std::size_t i = 0; i < queue.size(); ++i) {
            const auto left = queue[i];
            const auto next_depth = distance[left] + 1;
            if (next_depth > shortest) {
                break;
            }
            for (const auto right : adjacency[left]) {
                assert(right < right_count);
                const auto mate = result.right_to_left[right];
                if (mate == left_count) {
                    shortest = next_depth;
                } else if (next_depth < shortest && distance[mate] == infinity) {
                    distance[mate] = next_depth;
                    queue.push_back(mate);
                }
            }
        }
        if (shortest == infinity) {
            return result;
        }

        std::fill(next_edge.begin(), next_edge.end(), 0);
        for (const auto root : queue) {
            if (distance[root] != 0 || result.left_to_right[root] != right_count) {
                continue;
            }
            path.push_back(root);
            while (!path.empty()) {
                const auto left = path.back();
                auto& cursor = next_edge[left];
                if (cursor == adjacency[left].size()) {
                    distance[left] = infinity;
                    path.pop_back();
                    continue;
                }
                const auto right = adjacency[left][cursor++];
                const auto mate = result.right_to_left[right];
                const auto next_depth = distance[left] + 1;
                if (mate == left_count && next_depth == shortest) {
                    // Flip the path backward. Each old match leads to the preceding left vertex.
                    auto available = right;
                    for (auto it = path.rbegin(); it != path.rend(); ++it) {
                        const auto old_match = result.left_to_right[*it];
                        result.left_to_right[*it] = available;
                        result.right_to_left[available] = *it;
                        available = old_match;
                    }
                    path.clear();
                    ++result.size;
                } else if (mate != left_count && next_depth < shortest && distance[mate] == next_depth) {
                    path.push_back(mate);
                }
            }
        }
    }
}

}  // namespace cp

#endif
