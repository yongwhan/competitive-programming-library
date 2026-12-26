// SPDX-License-Identifier: MIT
#ifndef CP_GOMORY_HU_TREE_HPP
#define CP_GOMORY_HU_TREE_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

#include "graphs/flow_network.hpp"

namespace cp {

struct GomoryHuEdge {
    std::size_t from, to;
    std::uint64_t capacity;
};

// Cut-equivalent tree for an undirected capacitated graph.
class GomoryHuTree {
public:
    GomoryHuTree(std::size_t vertices, const std::vector<GomoryHuEdge>& edges) : depth_(vertices) {
        std::vector<std::size_t> parent(vertices);
        std::vector<std::uint64_t> weight(vertices);
        for (std::size_t source = 1; source < vertices; ++source) {
            const auto sink = parent[source];
            FlowNetwork network(vertices);
            for (const auto& edge : edges) {
                if (edge.capacity != 0) {
                    network.add_arc(edge.from, edge.to, edge.capacity);
                    network.add_arc(edge.to, edge.from, edge.capacity);
                }
            }
            const auto cut = network.send(source, sink);
            const auto side = network.residual_reachable(source);
            if (side[sink]) {
                throw std::overflow_error("Gomory-Hu cut exceeds uint64_t");
            }

            // Move every old child on the source side, including finalized edges.
            // Their weights stay attached to the child.
            for (std::size_t v = 1; v < vertices; ++v) {
                if (v != source && parent[v] == sink && side[v]) {
                    parent[v] = source;
                }
            }
            if (sink != 0 && side[parent[sink]]) {
                parent[source] = parent[sink];
                parent[sink] = source;
                weight[source] = weight[sink];
                weight[sink] = cut;
            } else {
                weight[source] = cut;
            }
        }

        for (std::size_t v = 1; v < vertices; ++v) {
            edges_.push_back({v, parent[v], weight[v]});
        }
        if (vertices != 0) {
            index_tree();
        }
    }

    const std::vector<GomoryHuEdge>& edges() const { return edges_; }

    // Endpoints must be distinct. The minimum edge on their path is the cut value.
    std::uint64_t min_cut(std::size_t u, std::size_t v) const {
        assert(u < depth_.size() && v < depth_.size() && u != v);
        if (depth_[u] < depth_[v]) {
            std::swap(u, v);
        }
        auto result = std::numeric_limits<std::uint64_t>::max();
        for (std::size_t k = 0, difference = depth_[u] - depth_[v]; difference != 0; ++k, difference /= 2) {
            if (difference % 2 != 0) {
                result = std::min(result, minimum_[k][u]);
                u = up_[k][u];
            }
        }
        if (u == v) {
            return result;
        }
        for (std::size_t k = up_.size(); k-- > 0;) {
            if (up_[k][u] != up_[k][v]) {
                result = std::min({result, minimum_[k][u], minimum_[k][v]});
                u = up_[k][u];
                v = up_[k][v];
            }
        }
        return std::min({result, minimum_[0][u], minimum_[0][v]});
    }

private:
    void index_tree() {
        const auto count = depth_.size();
        std::vector<std::vector<std::pair<std::size_t, std::uint64_t>>> adjacency(count);
        for (const auto& [from, to, capacity] : edges_) {
            adjacency[from].emplace_back(to, capacity);
            adjacency[to].emplace_back(from, capacity);
        }

        std::vector<std::size_t> order{0}, parent(count, count);
        std::vector<std::uint64_t> weight(count, std::numeric_limits<std::uint64_t>::max());
        parent[0] = 0;
        for (std::size_t i = 0; i < order.size(); ++i) {
            const auto from = order[i];
            for (const auto& [to, capacity] : adjacency[from]) {
                if (to != parent[from]) {
                    parent[to] = from;
                    weight[to] = capacity;
                    depth_[to] = depth_[from] + 1;
                    order.push_back(to);
                }
            }
        }
        up_.push_back(std::move(parent));
        minimum_.push_back(std::move(weight));
        for (std::size_t span = count / 2; span != 0; span /= 2) {
            const auto& previous = up_.back();
            const auto& previous_minimum = minimum_.back();
            std::vector<std::size_t> ancestors(count);
            std::vector<std::uint64_t> weights(count);
            for (std::size_t v = 0; v < count; ++v) {
                ancestors[v] = previous[previous[v]];
                weights[v] = std::min(previous_minimum[v], previous_minimum[previous[v]]);
            }
            up_.push_back(std::move(ancestors));
            minimum_.push_back(std::move(weights));
        }
    }

    std::vector<GomoryHuEdge> edges_;
    std::vector<std::size_t> depth_;
    std::vector<std::vector<std::size_t>> up_;
    std::vector<std::vector<std::uint64_t>> minimum_;
};

}  // namespace cp
#endif
