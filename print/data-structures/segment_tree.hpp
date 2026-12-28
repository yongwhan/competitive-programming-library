// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SEGMENT_TREE_HPP
#define CP_PRINT_SEGMENT_TREE_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <vector>
#include "data-structures/point_range_fold.hpp"

namespace cp {
using std::size_t;
using std::vector;

template<class T, class Op>
class SegmentTree : public PointRangeFold<T,Op> {
    size_t count;
    static size_t capacity(size_t n) {
        size_t p = 1;
        while (p < n) p *= 2;
        return p;
    }

public:
    SegmentTree(const vector<T>& values, T id, Op op)
        : PointRangeFold<T,Op>(capacity(values.size()),id,op), count(values.size()) {
        auto n = this->base;
        std::copy(CP_ALL(values),this->tree.begin()+n);
        for (auto i = n; --i;) this->pull(i);
    }

    size_t size() const { return count; }
    T all_fold() const { return this->tree[1]; }
};
} // namespace cp
#endif
