// SPDX-License-Identifier: MIT

#ifndef CP_DISJOINT_SET_HPP
#define CP_DISJOINT_SET_HPP

#include <cassert>
#include <cstddef>
#include <numeric>
#include <utility>
#include <vector>

namespace cp {

class DisjointSet {
public:
    // Elements are numbered from 0 through count - 1.
    explicit DisjointSet(std::size_t count)
        : parent_(count), size_(count, 1) {
        std::iota(parent_.begin(), parent_.end(), std::size_t{0});
    }

    std::size_t find(std::size_t element) {
        assert(element < parent_.size());
        while (element != parent_[element]) {
            parent_[element] = parent_[parent_[element]];
            element = parent_[element];
        }
        return element;
    }

    // Returns whether the two components were joined.
    bool unite(std::size_t first, std::size_t second) {
        first = find(first);
        second = find(second);
        if (first == second) {
            return false;
        }
        if (size_[first] < size_[second]) {
            std::swap(first, second);
        }
        parent_[second] = first;
        size_[first] += size_[second];
        return true;
    }

    bool connected(std::size_t first, std::size_t second) {
        return find(first) == find(second);
    }

    std::size_t component_size(std::size_t element) {
        return size_[find(element)];
    }

private:
    std::vector<std::size_t> parent_;
    std::vector<std::size_t> size_;
};

}  // namespace cp

#endif
