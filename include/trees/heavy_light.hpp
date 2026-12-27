// SPDX-License-Identifier: MIT
#ifndef CP_HEAVY_LIGHT_HPP
#define CP_HEAVY_LIGHT_HPP

#include "graphs/unweighted_graph.hpp"

#include <array>
#include <cassert>
#include <cstddef>
#include <limits>
#include <utility>
#include <vector>

namespace cp {

class HeavyLight {
public:
    struct Segment {
        std::size_t begin;
        std::size_t end;
        bool reversed;
    };

    // Requires a nonempty connected undirected tree with valid vertex indices.
    HeavyLight(const AdjacencyList& tree, std::size_t root)
        : parent_(tree.size(), tree.size()), depth_(tree.size()), size_(tree.size(), 1),
          head_(tree.size()), position_(tree.size()) {
        const auto count = tree.size();
        assert(root < count);
        std::vector<std::size_t> order{root};
        order.reserve(count);
        parent_[root] = root;
        for (std::size_t i = 0; i < order.size(); ++i) {
            const auto vertex = order[i];
            for (const auto to : tree[vertex]) {
                assert(to < count);
                if (parent_[to] == count) {
                    parent_[to] = vertex;
                    depth_[to] = depth_[vertex] + 1;
                    order.push_back(to);
                }
            }
        }
        assert(order.size() == count);

        std::vector<std::size_t> heavy(count, count);
        for (auto i = order.size(); i > 1; --i) {
            const auto vertex = order[i - 1];
            const auto parent = parent_[vertex];
            size_[parent] += size_[vertex];
            if (heavy[parent] == count || size_[heavy[parent]] < size_[vertex]) {
                heavy[parent] = vertex;
            }
        }

        // Finish each heavy chain before visiting its deferred light subtrees.
        std::vector<std::size_t> pending{root};
        vertex_at_.reserve(count);
        while (!pending.empty()) {
            const auto head = pending.back();
            pending.pop_back();
            for (auto vertex = head; vertex != count; vertex = heavy[vertex]) {
                head_[vertex] = head;
                position_[vertex] = vertex_at_.size();
                vertex_at_.push_back(vertex);
                for (const auto to : tree[vertex]) {
                    if (to != parent_[vertex] && to != heavy[vertex]) {
                        pending.push_back(to);
                    }
                }
            }
        }
    }

    std::size_t position(std::size_t vertex) const {
        assert(vertex < position_.size());
        return position_[vertex];
    }

    std::size_t vertex_at(std::size_t position) const {
        assert(position < vertex_at_.size());
        return vertex_at_[position];
    }

    std::pair<std::size_t, std::size_t> subtree(std::size_t vertex) const {
        const auto begin = position(vertex);
        return {begin, begin + size_[vertex]};
    }

    std::size_t depth(std::size_t vertex) const {
        assert(vertex < depth_.size());
        return depth_[vertex];
    }

    std::size_t lca(std::size_t first, std::size_t second) const {
        assert(first < head_.size() && second < head_.size());
        while (head_[first] != head_[second]) {
            if (depth_[head_[first]] < depth_[head_[second]]) {
                std::swap(first, second);
            }
            first = parent_[head_[first]];
        }
        return depth_[first] < depth_[second] ? first : second;
    }

    // Segments are visited in first-to-second order. Reverse traversal within
    // segments marked reversed. In edge mode, store each edge at its child.
    template <class Visit>
    void for_each_path_segment(std::size_t first, std::size_t second, bool edges, Visit visit) const {
        assert(first < head_.size() && second < head_.size());
        // Each change of chain crosses a light edge and at least doubles subtree size.
        std::array<Segment, std::numeric_limits<std::size_t>::digits> suffix;
        std::size_t suffix_size = 0;
        while (head_[first] != head_[second]) {
            const auto first_head = head_[first];
            const auto second_head = head_[second];
            if (depth_[first_head] >= depth_[second_head]) {
                visit(Segment{position_[first_head], position_[first] + 1, true});
                first = parent_[first_head];
            } else {
                suffix[suffix_size++] = {position_[second_head], position_[second] + 1, false};
                second = parent_[second_head];
            }
        }

        const auto offset = static_cast<std::size_t>(edges);
        if (position_[first] > position_[second]) {
            const auto begin = position_[second] + offset;
            visit(Segment{begin, position_[first] + 1, true});
        } else {
            const auto begin = position_[first] + offset;
            if (begin <= position_[second]) {
                visit(Segment{begin, position_[second] + 1, false});
            }
        }
        while (suffix_size > 0) {
            visit(suffix[--suffix_size]);
        }
    }

    std::vector<Segment> path(std::size_t first, std::size_t second, bool edges = false) const {
        std::vector<Segment> result;
        for_each_path_segment(first, second, edges, [&](Segment segment) { result.push_back(segment); });
        return result;
    }

private:
    std::vector<std::size_t> parent_;
    std::vector<std::size_t> depth_;
    std::vector<std::size_t> size_;
    std::vector<std::size_t> head_;
    std::vector<std::size_t> position_;
    std::vector<std::size_t> vertex_at_;
};

}  // namespace cp
#endif
