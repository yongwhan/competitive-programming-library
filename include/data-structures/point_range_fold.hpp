// SPDX-License-Identifier: MIT
#ifndef CP_POINT_RANGE_FOLD_HPP
#define CP_POINT_RANGE_FOLD_HPP
#include <cstddef>
#include <vector>

namespace cp {
using std::size_t;
using std::vector;

template<class T, class Op>
class PointRangeFold {
protected:
    size_t base;
    T unit;
    Op op;
    vector<T> tree;

    void pull(size_t i) { tree[i] = op(tree[2*i],tree[2*i+1]); }

public:
    PointRangeFold(size_t n, T id, Op combine)
        : base(n), unit(id), op(combine), tree(2*n,id) {}

    void set(size_t i, const T& x) {
        tree[i += base] = x;
        while (i /= 2) pull(i);
    }

    T fold(size_t l, size_t r) const {
        T left = unit, right = unit;
        for (l += base, r += base; l < r; l /= 2, r /= 2) {
            if (l%2) left = op(left,tree[l++]);
            if (r%2) right = op(tree[--r],right);
        }
        return op(left,right);
    }
};
} // namespace cp
#endif
