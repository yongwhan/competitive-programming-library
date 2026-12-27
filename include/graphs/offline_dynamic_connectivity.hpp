// SPDX-License-Identifier: MIT
#ifndef CP_OFFLINE_DYNAMIC_CONNECTIVITY_HPP
#define CP_OFFLINE_DYNAMIC_CONNECTIVITY_HPP

#include <cassert>
#include <cstddef>
#include <utility>
#include <vector>

#include "data-structures/rollback_disjoint_set.hpp"

namespace cp {

// Offline undirected connectivity with half-open edge lifetimes.
class OfflineDynamicConnectivity {
public:
    OfflineDynamicConnectivity(std::size_t vertices, std::size_t times)
        : vertices_(vertices), times_(times) {
        while (leaves_ < times_) {
            leaves_ *= 2;
        }
        edges_.resize(2 * leaves_);
    }

    void add_edge(std::size_t begin, std::size_t end, std::size_t first, std::size_t second) {
        assert(begin <= end && end <= times_);
        assert(first < vertices_ && second < vertices_);
        begin += leaves_;
        end += leaves_;
        while (begin < end) {
            if (begin % 2 != 0) {
                edges_[begin++].emplace_back(first, second);
            }
            if (end % 2 != 0) {
                edges_[--end].emplace_back(first, second);
            }
            begin /= 2;
            end /= 2;
        }
    }

    // The callback may query the DSU for this time. Its state changes as the traversal continues.
    template<class Visit>
    void run(Visit&& visit) const {
        RollbackDisjointSet sets(vertices_);
        traverse(1, sets, visit);
    }

private:
    template<class Visit>
    void traverse(std::size_t node, RollbackDisjointSet& sets, Visit& visit) const {
        const auto snapshot = sets.snapshot();
        for (const auto& [first, second] : edges_[node]) {
            sets.unite(first, second);
        }
        if (node < leaves_) {
            traverse(node * 2, sets, visit);
            traverse(node * 2 + 1, sets, visit);
        } else if (node - leaves_ < times_) {
            visit(node - leaves_, std::as_const(sets));
        }
        sets.rollback(snapshot);
    }

    std::size_t vertices_;
    std::size_t times_;
    std::size_t leaves_ = 1;
    std::vector<std::vector<std::pair<std::size_t, std::size_t>>> edges_;
};

}  // namespace cp
#endif
