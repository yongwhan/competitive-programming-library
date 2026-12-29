// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>
#include <vector>

int main() {
    std::mt19937 random(734209);
    for (int left = 0; left <= 7; ++left) for (int right = 0; right <= 7; ++right) {
        for (int trial = 0; trial < 30; ++trial) {
            cp::AdjacencyList graph(left);
            std::vector<int> best(1 << right, -1);
            best[0] = 0;
            for (auto& neighbors : graph) {
                for (int v = 0; v < right; ++v) if (random() % 3 == 0) {
                    neighbors.push_back(v);
                    if (random() % 4 == 0) neighbors.push_back(v);
                }
                auto next = best;
                for (int mask = 0; mask < int(best.size()); ++mask) if (best[mask] >= 0) {
                    for (int v : neighbors) if ((mask & (1 << v)) == 0) {
                        next[mask | (1 << v)] = best[mask] + 1;
                    }
                }
                best.swap(next);
            }
            const auto match = cp::hopcroft_karp(graph, right);
            assert(match.size == std::size_t(*std::max_element(best.begin(), best.end())));
            std::size_t count = 0;
            for (int v = 0; v < right; ++v) {
                const auto u = match.right_to_left[v];
                if (u == graph.size()) continue;
                assert(u < graph.size() && match.left_to_right[u] == std::size_t(v));
                assert(std::find(graph[u].begin(), graph[u].end(), v) != graph[u].end());
                ++count;
            }
            assert(count == match.size);
            const auto [flow_size, right_mates] = cp::bipartite_right_matching(graph,right);
            assert(flow_size == match.size);
            std::vector<bool> used(left);
            count = 0;
            for (int v = 0; v < right; ++v) {
                auto u = right_mates[v];
                if (u == graph.size()) continue;
                assert(u < graph.size() && !used[u]);
                assert(std::find(graph[u].begin(),graph[u].end(),v) != graph[u].end());
                used[u] = true;
                ++count;
            }
            assert(count == flow_size);
        }
    }
    constexpr std::size_t size = 100'000;
    cp::AdjacencyList chain(size);
    for (std::size_t u = 0; u + 1 < size; ++u) chain[u] = {u, u + 1};
    chain.back() = {0};
    const auto match = cp::hopcroft_karp(chain, size);
    assert(match.size == size && match.left_to_right.back() == 0);
    const auto [flow_size, right_mates] = cp::bipartite_right_matching(chain,size);
    assert(flow_size == size && right_mates[0] == size-1);
}
