// SPDX-License-Identifier: MIT
#ifndef CP_BLOCKED_REACHABILITY_HPP
#define CP_BLOCKED_REACHABILITY_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "graphs/strongly_connected_components.hpp"
#include "numerical-algorithms/packed_counts.hpp"

namespace cp {
namespace reachability_detail {

// Process 1024 destination bits at a time. Vertices have topological IDs.
class DestinationBlock {
public:
    static constexpr std::size_t width = 1024;

    explicit DestinationBlock(std::size_t vertices) : bits_(vertices * (width / 64)) {}

    void fill(const AdjacencyList& graph, std::size_t first, std::size_t end) {
        words_ = (end - first + 63) / 64;
        const auto active = graph.size() * words_;
        std::fill(bits_.begin(), bits_.begin() + active, std::uint64_t{0});
        for (std::size_t u = end; u-- > 0;) {
            auto* result = bits_.data() + u * words_;
            if (u >= first) result[(u - first) / 64] = std::uint64_t{1} << ((u - first) % 64);
            for (auto v : graph[u]) {
                if (v >= end) continue;
                const auto* suffix = bits_.data() + v * words_;
                for (std::size_t w = 0; w < words_; ++w) result[w] |= suffix[w];
            }
        }
    }

    std::size_t count(std::size_t vertex) const {
        const auto* row = bits_.data() + vertex * words_;
        std::size_t total = 0;
        for (std::size_t w = 0; w < words_; ++w) total += population_count_64(row[w]);
        return total;
    }

    bool test(std::size_t vertex, std::size_t offset) const {
        return (bits_[vertex * words_ + offset / 64] >> (offset % 64)) & 1u;
    }

private:
    std::vector<std::uint64_t> bits_;
    std::size_t words_ = 0;
};

inline AdjacencyList condensation(const AdjacencyList& graph, const StrongComponents& scc) {
    AdjacencyList dag(scc.count);
    for (std::size_t u = 0; u < graph.size(); ++u) {
        for (auto v : graph[u]) {
            if (scc.component[u] != scc.component[v]) dag[scc.component[u]].push_back(scc.component[v]);
        }
    }
    for (auto& edges : dag) {
        std::sort(edges.begin(), edges.end());
        edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
    }
    return dag;
}

}  // namespace reachability_detail

// For a DAG, count destinations reachable from each vertex, including itself.
inline std::vector<std::size_t> dag_reachable_vertex_counts(const AdjacencyList& graph) {
    const auto scc = strongly_connected_components(graph);
    assert(scc.count == graph.size());
    const auto dag = reachability_detail::condensation(graph, scc);
    using Block = reachability_detail::DestinationBlock;
    Block block(dag.size());
    std::vector<std::size_t> counts(graph.size()), result(graph.size());
    for (std::size_t first = 0; first < dag.size(); first += Block::width) {
        const auto end = std::min(first + Block::width, dag.size());
        block.fill(dag, first, end);
        for (std::size_t u = 0; u < end; ++u) counts[u] += block.count(u);
    }
    for (std::size_t u = 0; u < graph.size(); ++u) result[u] = counts[scc.component[u]];
    return result;
}

// Offline reachability in a directed graph, allowing cycles and zero-length paths.
inline std::vector<bool> directed_reachability_queries(
    const AdjacencyList& graph, const std::vector<std::pair<std::size_t, std::size_t>>& queries) {
    const auto scc = strongly_connected_components(graph);
    const auto dag = reachability_detail::condensation(graph, scc);
    using Block = reachability_detail::DestinationBlock;
    std::vector<std::vector<std::size_t>> by_block((dag.size() + Block::width - 1) / Block::width);
    std::vector<bool> answers(queries.size());
    for (std::size_t i = 0; i < queries.size(); ++i) {
        const auto [u, v] = queries[i];
        const auto a = scc.component[u], b = scc.component[v];
        if (a == b) answers[i] = true;
        else if (a < b) by_block[b / Block::width].push_back(i);
    }
    Block block(dag.size());
    for (std::size_t index = 0; index < by_block.size(); ++index) {
        if (by_block[index].empty()) continue;
        const auto first = index * Block::width;
        block.fill(dag, first, std::min(first + Block::width, dag.size()));
        for (auto i : by_block[index]) {
            const auto [u, v] = queries[i];
            answers[i] = block.test(scc.component[u], scc.component[v] - first);
        }
    }
    return answers;
}

}  // namespace cp
#endif
