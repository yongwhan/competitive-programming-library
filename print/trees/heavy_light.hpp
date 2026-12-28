// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_HEAVY_LIGHT_HPP
#define CP_PRINT_HEAVY_LIGHT_HPP
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>
#include "trees/heavy_path_layout.hpp"

namespace cp {
using std::pair;
using std::size_t;
using std::vector;
using AdjacencyList = std::vector<std::vector<std::size_t>>;

class HeavyLight : private HeavyPathLayout {
    using Vertex = size_t;

public:
    struct Segment { Vertex begin, end; bool reversed; };

    using HeavyPathLayout::HeavyPathLayout;
    using HeavyPathLayout::position;
    using HeavyPathLayout::vertex_at;
    using HeavyPathLayout::subtree;

    template<class Visit>
    void for_each_path_segment(Vertex a, Vertex b, bool edges, Visit visit) const {
        vector<Segment> suffix;
        while (head_[a] != head_[b]) {
            // The later head cannot be an ancestor of the earlier head.
            if (position_[head_[a]] > position_[head_[b]]) {
                visit(Segment{position_[head_[a]], position_[a]+1, true});
                a = parent_[head_[a]];
            } else {
                suffix.push_back({position_[head_[b]], position_[b]+1, false});
                b = parent_[head_[b]];
            }
        }
        auto [lo, hi] = std::minmax(position_[a],position_[b]);
        if (lo+edges <= hi) visit(Segment{lo+edges,hi+1,position_[a] > position_[b]});
        for (auto i = suffix.size(); i-- > 0;) visit(suffix[i]);
    }
};
} // namespace cp
#endif
