// SPDX-License-Identifier: MIT

#include <cassert>

#include "data-structures/disjoint_set.hpp"
#include "data-structures/fenwick_tree.hpp"

int main() {
    cp::DisjointSet sets(6);
    assert(sets.component_size(5) == 1);
    assert(!sets.connected(0, 1));
    assert(sets.unite(0, 1));
    assert(sets.unite(2, 3));
    assert(sets.unite(1, 3));
    assert(!sets.unite(0, 2));
    assert(sets.connected(0, 3));
    assert(sets.component_size(2) == 4);
    assert(!sets.connected(3, 4));

    const cp::FenwickTree empty(0);
    assert(empty.prefix_sum(0) == 0);
    cp::FenwickTree sums(5);
    sums.add(0, 6);
    sums.add(2, -4);
    sums.add(4, 7);
    sums.add(2, 1);
    assert(sums.prefix_sum(0) == 0);
    assert(sums.prefix_sum(5) == 10);
    assert(sums.range_sum(1, 4) == -3);
    assert(sums.range_sum(4, 5) == 7);
    assert(sums.range_sum(2, 2) == 0);
}
