// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_ROLLBACK_DISJOINT_SET_HPP
#define CP_PRINT_ROLLBACK_DISJOINT_SET_HPP
#include <cstddef>
#include "data-structures/rollback_union_find.hpp"

namespace cp {
class RollbackDisjointSet : public RollbackUnionFind {
public:
    using RollbackUnionFind::RollbackUnionFind;

    std::size_t components() const { return link.size()-snapshot(); }
    bool connected(int a, int b) const { return find(a) == find(b); }
};
} // namespace cp
#endif
