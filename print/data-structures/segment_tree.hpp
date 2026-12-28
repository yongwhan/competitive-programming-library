// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_SEGMENT_TREE_HPP
#define CP_PRINT_SEGMENT_TREE_HPP
#include "../notation.hpp"
#include <algorithm>
#include <cstddef>
#include <vector>

namespace cp {
using std::size_t;
using std::vector;
using std::copy;

template<class T, class Op>
class SegmentTree {
    using Index = size_t;
    Index base = 1, count;
    T identity;
    Op op;
    vector<T> tree;

    void pull(Index i) { tree[i] = op(tree[2*i],tree[2*i+1]); }

public:
    SegmentTree(const vector<T>& values, T identity, Op op)
        : count(values.size()), identity(identity), op(op) {
        while (base < count) base *= 2;
        tree.assign(2 * base, identity);
        copy(CP_ALL(values),tree.begin()+base);
        for (auto i = base; --i;) pull(i);
    }

    Index size() const { return count; }
    T all_fold() const { return tree[1]; }

    void set(Index i, const T& value) {
        tree[i += base] = value;
        while (i /= 2) pull(i);
    }

    T fold(Index l, Index r) const {
        T front = identity, back = identity;
        for (l += base, r += base; l < r; l /= 2, r /= 2) {
            if (l % 2) front = op(front, tree[l++]);
            if (r % 2) back = op(tree[--r], back);
        }
        return op(front, back);
    }
};
} // namespace cp
#endif
