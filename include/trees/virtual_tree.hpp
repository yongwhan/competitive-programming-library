// SPDX-License-Identifier: MIT
#ifndef CP_VIRTUAL_TREE_HPP
#define CP_VIRTUAL_TREE_HPP

#include "trees/heavy_light.hpp"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <vector>

namespace cp {

struct VirtualTree {
    struct Vertex {
        std::size_t vertex;
        std::optional<std::size_t> parent;  // Index in vertices, empty at the root.
        std::size_t distance;              // Original edge count to the parent.
    };
    std::vector<Vertex> vertices;
};

inline VirtualTree build_virtual_tree(const HeavyLight& tree, std::vector<std::size_t> terminals) {
    VirtualTree result;
    if (terminals.empty()) {
        return result;
    }
    const auto by_position = [&tree](std::size_t a, std::size_t b) {
        return tree.position(a) < tree.position(b);
    };
    std::sort(terminals.begin(), terminals.end(), by_position);
    terminals.erase(std::unique(terminals.begin(), terminals.end()), terminals.end());

    const auto distinct = terminals.size();
    for (std::size_t i = 1; i < distinct; ++i) {
        const auto ancestor = tree.lca(terminals[i - 1], terminals[i]);
        terminals.push_back(ancestor);
    }
    std::sort(terminals.begin(), terminals.end(), by_position);
    terminals.erase(std::unique(terminals.begin(), terminals.end()), terminals.end());

    std::vector<std::size_t> ancestors;
    result.vertices.reserve(terminals.size());
    for (const auto vertex : terminals) {
        const auto position = tree.position(vertex);
        while (!ancestors.empty() &&
               tree.subtree(result.vertices[ancestors.back()].vertex).second <= position) {
            ancestors.pop_back();
        }
        if (ancestors.empty()) {
            result.vertices.push_back({vertex, std::nullopt, 0});
        } else {
            const auto parent = ancestors.back();
            result.vertices.push_back({vertex, parent,
                                       tree.depth(vertex) - tree.depth(result.vertices[parent].vertex)});
        }
        ancestors.push_back(result.vertices.size() - 1);
    }
    return result;
}

}  // namespace cp
#endif
