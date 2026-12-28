// SPDX-License-Identifier: MIT
#ifndef CP_CARTESIAN_TREE_HPP
#define CP_CARTESIAN_TREE_HPP

#include <cstddef>
#include <functional>
#include <vector>

namespace cp {

// Inorder indices are 0..n-1. Ties prefer lower indices. The root parents itself.
template <class Value, class Less = std::less<>>
std::vector<std::size_t> cartesian_tree_parents(const std::vector<Value>& values, Less less = {}) {
    std::vector<std::size_t> parent(values.size()), spine;
    spine.reserve(values.size());
    for (std::size_t i = 0; i < values.size(); ++i) {
        auto displaced = i;
        while (!spine.empty() && less(values[i], values[spine.back()])) {
            displaced = spine.back();
            spine.pop_back();
        }
        parent[displaced] = i;
        parent[i] = spine.empty() ? i : spine.back();
        spine.push_back(i);
    }
    return parent;
}

}  // namespace cp
#endif
