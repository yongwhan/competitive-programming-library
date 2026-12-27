// SPDX-License-Identifier: MIT
#ifndef CP_DIRECTED_ARBORESCENCE_HPP
#define CP_DIRECTED_ARBORESCENCE_HPP

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

struct ArborescenceEdge {
    std::size_t from, to;
    std::int64_t weight;
};

namespace arborescence_detail {

class IncomingHeaps {
public:
    explicit IncomingHeaps(const std::vector<ArborescenceEdge>& edges) {
        nodes_.reserve(edges.size() + 1);
        for (const auto& edge : edges) {
            nodes_.push_back({edge.weight, 0, 0, 0, 1});
        }
    }

    std::size_t meld(std::size_t a, std::size_t b) {
        if (a == 0 || b == 0) {
            return a == 0 ? b : a;
        }
        if (std::pair{nodes_[b].weight, b} < std::pair{nodes_[a].weight, a}) {
            std::swap(a, b);
        }
        push(a);
        auto& node = nodes_[a];
        node.right = meld(node.right, b);
        if (nodes_[node.left].rank < nodes_[node.right].rank) {
            std::swap(node.left, node.right);
        }
        node.rank = nodes_[node.right].rank + 1;
        return a;
    }

    std::size_t pop(std::size_t root) {
        push(root);
        return meld(nodes_[root].left, nodes_[root].right);
    }

    std::int64_t weight(std::size_t root) const { return nodes_[root].weight; }

    void subtract(std::size_t root, std::int64_t amount) {
        if (root != 0) {
            nodes_[root].weight -= amount;
            nodes_[root].pending += amount;
        }
    }

private:
    struct Node {
        std::int64_t weight, pending;
        std::size_t left, right, rank;
    };

    void push(std::size_t root) {
        auto& node = nodes_[root];
        if (node.pending != 0) {
            subtract(node.left, node.pending);
            subtract(node.right, node.pending);
            node.pending = 0;
        }
    }

    std::vector<Node> nodes_{{0, 0, 0, 0, 0}};
};

}  // namespace arborescence_detail

// The result gives the original incoming edge index for each vertex, or edges.size() at root.
inline std::optional<std::vector<std::size_t>> minimum_arborescence(
    std::size_t vertices, std::size_t root, const std::vector<ArborescenceEdge>& edges) {
    assert(root < vertices);
    const auto absent = 2 * vertices;
    const auto no_edge = edges.size();
    std::vector<std::size_t> parent(absent), seen(absent, absent), incoming(absent, no_edge), heap(absent);
    std::vector<std::vector<std::size_t>> children(absent);
    std::iota(parent.begin(), parent.end(), std::size_t{0});
    const auto component = [&](std::size_t vertex) {
        while (vertex != parent[vertex]) {
            parent[vertex] = parent[parent[vertex]];
            vertex = parent[vertex];
        }
        return vertex;
    };

    arborescence_detail::IncomingHeaps heaps(edges);
    for (std::size_t edge = 0; edge < edges.size(); ++edge) {
        const auto [from, to, weight] = edges[edge];
        assert(from < vertices && to < vertices);
        if (from != to && to != root) {
            heap[to] = heaps.meld(heap[to], edge + 1);
        }
    }

    seen[root] = root;
    std::size_t used = vertices;
    std::vector<std::size_t> path;
    for (std::size_t start = 0; start < vertices; ++start) {
        if (seen[component(start)] != absent) {
            continue;
        }
        auto current = start;
        path.clear();
        while (seen[current] == absent) {
            seen[current] = start;
            path.push_back(current);
            auto& queue = heap[current];
            while (queue != 0 && component(edges[queue - 1].from) == current) {
                queue = heaps.pop(queue);
            }
            if (queue == 0) {
                return std::nullopt;
            }
            const auto edge = queue - 1;
            incoming[current] = edge;
            const auto cost = heaps.weight(queue);
            queue = heaps.pop(queue);
            heaps.subtract(queue, cost);

            const auto predecessor = component(edges[edge].from);
            if (seen[predecessor] != start) {
                current = predecessor;
                continue;
            }

            const auto cycle = used++;
            // The suffix beginning at predecessor follows the chosen incoming edges around the cycle.
            while (true) {
                const auto child = path.back();
                path.pop_back();
                parent[child] = cycle;
                children[cycle].push_back(child);
                heap[cycle] = heaps.meld(heap[cycle], heap[child]);
                if (child == predecessor) {
                    break;
                }
            }
            current = cycle;
        }
    }

    // Give each contraction subtree an interval of leaf ranks. An entering edge replaces
    // the selected edge at the unique child whose interval contains its destination.
    std::vector<std::size_t> begin(absent), end(absent);
    struct Frame {
        std::size_t node, next_child;
    };
    std::vector<Frame> stack;
    std::size_t next_leaf = 0;
    for (std::size_t top = 0; top < used; ++top) {
        if (component(top) != top) {
            continue;
        }
        begin[top] = next_leaf;
        stack.push_back({top, 0});
        while (!stack.empty()) {
            auto& frame = stack.back();
            if (frame.next_child == children[frame.node].size()) {
                if (frame.node < vertices) {
                    ++next_leaf;
                }
                end[frame.node] = next_leaf;
                stack.pop_back();
                continue;
            }
            const auto child = children[frame.node][frame.next_child++];
            begin[child] = next_leaf;
            stack.push_back({child, 0});
        }
    }
    for (std::size_t node = used; node-- > vertices;) {
        const auto edge = incoming[node];
        assert(edge != no_edge);
        const auto destination = begin[edges[edge].to];
        for (const auto child : children[node]) {
            if (begin[child] <= destination && destination < end[child]) {
                incoming[child] = edge;
                break;
            }
        }
    }
    incoming.resize(vertices);
    return incoming;
}

}  // namespace cp
#endif
