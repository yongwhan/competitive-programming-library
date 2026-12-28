// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_DISJOINT_SET_HPP
#define CP_PRINT_DISJOINT_SET_HPP
#include <algorithm>
#include <cstddef>
#include <vector>

namespace cp {
using std::swap;
// Negative root links store component sizes.
class DisjointSet {
    std::vector<int> link;

public:
    explicit DisjointSet(std::size_t n) : link(n, -1) {}

    std::size_t find(std::size_t v) {
        if (link[v] < 0) return v;
        return link[v] = static_cast<int>(find(link[v]));
    }

    bool unite(std::size_t a, std::size_t b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (link[a] > link[b]) swap(a, b);
        link[a] += link[b];
        link[b] = static_cast<int>(a);
        return true;
    }

    bool connected(std::size_t a, std::size_t b) { return find(a) == find(b); }
    std::size_t component_size(std::size_t v) { return -link[find(v)]; }
};
} // namespace cp
#endif
