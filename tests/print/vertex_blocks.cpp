// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>
#include <utility>
#include <vector>

int main() {
    std::mt19937 rng(72193);
    for (int trial = 0; trial < 300; ++trial) {
        const int n = 1 + rng() % 7;
        std::vector<std::vector<std::pair<int,int>>> graph(n);
        int id = 0;
        for (int a = 0; a < n; ++a) for (int b = a; b < n; ++b) {
            if (rng() % 3 == 0) {
                const int copies = 1 + (rng() % 4 == 0);
                for (int copy = 0; copy < copies; ++copy, ++id) {
                    graph[a].emplace_back(b,id);
                    graph[b].emplace_back(a,id);
                }
            }
        }
        // Two vertices share a block if removing any third vertex leaves them
        // connected. Enumerate the maximal sets with this pairwise property.
        std::vector<int> neighbors(n, (1 << n) - 1);
        for (int skip = 0; skip <= n; ++skip) for (int start = 0; start < n; ++start) {
            if (start == skip) continue;
            int seen = 1 << start;
            std::vector<int> queue{start};
            for (std::size_t i = 0; i < queue.size(); ++i) {
                for (auto [v,edge] : graph[queue[i]]) if (v != skip && !(seen >> v & 1)) {
                    seen |= 1 << v;
                    queue.push_back(v);
                }
            }
            neighbors[start] &= seen | (1 << skip);
        }
        auto clique = [&](int mask) {
            for (int a = 0; a < n; ++a) {
                if ((mask >> a & 1) && (mask & ~neighbors[a])) return false;
            }
            return true;
        };
        std::vector<cp::Indices> expected;
        for (int mask = 1; mask < 1 << n; ++mask) if (clique(mask)) {
            bool maximal = true;
            for (int a = 0; a < n; ++a) if (!(mask >> a & 1) && clique(mask | (1 << a))) {
                maximal = false;
            }
            if (maximal) {
                auto& block = expected.emplace_back();
                for (int a = 0; a < n; ++a) if (mask >> a & 1) block.push_back(a);
            }
        }
        auto actual = cp::vertex_blocks(graph);
        for (auto& block : actual) std::sort(block.begin(),block.end());
        std::sort(actual.begin(),actual.end());
        std::sort(expected.begin(),expected.end());
        assert(actual == expected);
    }

    constexpr int vertices = 100'000;
    std::vector<std::vector<std::pair<int,int>>> chain(vertices);
    for (int v = 1; v < vertices; ++v) {
        chain[v-1].emplace_back(v,v);
        chain[v].emplace_back(v-1,v);
    }
    const auto blocks = cp::vertex_blocks(chain);
    assert(blocks.size() == vertices-1);
    for (const auto& block : blocks) assert(block.size() == 2);
}
