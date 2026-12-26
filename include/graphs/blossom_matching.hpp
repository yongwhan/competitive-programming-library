// SPDX-License-Identifier: MIT
#ifndef CP_BLOSSOM_MATCHING_HPP
#define CP_BLOSSOM_MATCHING_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <vector>

#include "graphs/unweighted_graph.hpp"

namespace cp {
namespace detail {

class BlossomSearch {
public:
    BlossomSearch(const AdjacencyList& graph, std::vector<std::size_t>& mate)
        : graph_(graph), mate_(mate), none_(graph.size()), parent_(none_), base_(none_),
          outer_(none_), on_path_(none_), in_blossom_(none_) {
        queue_.reserve(none_);
    }

    void augment_from(std::size_t root) {
        std::iota(base_.begin(), base_.end(), std::size_t{0});
        std::fill(parent_.begin(), parent_.end(), none_);
        std::fill(outer_.begin(), outer_.end(), false);
        queue_.clear();
        enqueue(root);
        for (std::size_t i = 0; i < queue_.size(); ++i) {
            const auto from = queue_[i];
            for (const auto to : graph_[from]) {
                assert(to < none_);
                if (base_[from] == base_[to] || mate_[from] == to) {
                    continue;
                }
                if (outer_[to]) {
                    contract(from, to);
                } else if (parent_[to] == none_) {
                    parent_[to] = from;
                    if (mate_[to] == none_) {
                        augment(to);
                        return;
                    }
                    enqueue(mate_[to]);
                }
            }
        }
    }

private:
    void enqueue(std::size_t vertex) {
        outer_[vertex] = true;
        queue_.push_back(vertex);
    }

    std::size_t common_base(std::size_t u, std::size_t v) {
        std::fill(on_path_.begin(), on_path_.end(), false);
        while (true) {
            u = base_[u];
            on_path_[u] = true;
            if (mate_[u] == none_) {
                break;
            }
            u = parent_[mate_[u]];
        }
        v = base_[v];
        while (!on_path_[v]) {
            v = base_[parent_[mate_[v]]];
        }
        return v;
    }

    void mark_path(std::size_t vertex, std::size_t child, std::size_t base) {
        while (base_[vertex] != base) {
            const auto partner = mate_[vertex];
            in_blossom_[base_[vertex]] = in_blossom_[base_[partner]] = true;
            // Keep enough predecessor information to lift a later augmenting path.
            parent_[vertex] = child;
            child = partner;
            vertex = parent_[partner];
        }
    }

    void contract(std::size_t u, std::size_t v) {
        const auto base = common_base(u, v);
        std::fill(in_blossom_.begin(), in_blossom_.end(), false);
        mark_path(u, v, base);
        mark_path(v, u, base);
        for (std::size_t vertex = 0; vertex < none_; ++vertex) {
            if (in_blossom_[base_[vertex]]) {
                base_[vertex] = base;
                if (!outer_[vertex]) {
                    enqueue(vertex);
                }
            }
        }
    }

    void augment(std::size_t vertex) {
        while (vertex != none_) {
            const auto previous = parent_[vertex];
            const auto next = mate_[previous];
            mate_[vertex] = previous;
            mate_[previous] = vertex;
            vertex = next;
        }
    }

    const AdjacencyList& graph_;
    std::vector<std::size_t>& mate_;
    std::size_t none_;
    std::vector<std::size_t> parent_, base_, queue_;
    std::vector<bool> outer_, on_path_, in_blossom_;
};

}  // namespace detail

// Maximum-cardinality matching in an undirected graph. Each unmatched vertex
// stores graph.size(). Add each edge in both directions.
inline std::vector<std::size_t> blossom_matching(const AdjacencyList& graph) {
    const auto count = graph.size();
    std::vector<std::size_t> mate(count, count);
    detail::BlossomSearch search(graph, mate);
    for (std::size_t vertex = 0; vertex < count; ++vertex) {
        if (mate[vertex] == count) {
            search.augment_from(vertex);
        }
    }
    return mate;
}

}  // namespace cp
#endif
