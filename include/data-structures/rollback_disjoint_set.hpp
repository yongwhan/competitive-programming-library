// SPDX-License-Identifier: MIT
#ifndef CP_ROLLBACK_DISJOINT_SET_HPP
#define CP_ROLLBACK_DISJOINT_SET_HPP

#include <cassert>
#include <cstddef>
#include <numeric>
#include <utility>
#include <vector>

namespace cp {

class RollbackDisjointSet {
public:
    explicit RollbackDisjointSet(std::size_t count)
        : parent_(count), size_(count, 1), components_(count) {
        std::iota(parent_.begin(), parent_.end(), std::size_t{0});
    }

    std::size_t find(std::size_t element) const {
        assert(element < parent_.size());
        while (parent_[element] != element) {
            element = parent_[element];
        }
        return element;
    }

    bool unite(std::size_t first, std::size_t second) {
        first = find(first);
        second = find(second);
        if (first == second) {
            return false;
        }
        if (size_[first] < size_[second]) {
            std::swap(first, second);
        }
        history_.push_back(second);
        parent_[second] = first;
        size_[first] += size_[second];
        --components_;
        return true;
    }

    std::size_t component_size(std::size_t element) const { return size_[find(element)]; }
    std::size_t components() const { return components_; }

    // Keep snapshots only while their history is still an ancestor of the current state.
    std::size_t snapshot() const { return history_.size(); }

    void rollback(std::size_t snapshot) {
        assert(snapshot <= history_.size());
        while (history_.size() > snapshot) {
            const auto child = history_.back();
            size_[parent_[child]] -= size_[child];
            parent_[child] = child;
            history_.pop_back();
            ++components_;
        }
    }

private:
    std::vector<std::size_t> parent_;
    std::vector<std::size_t> size_;
    std::vector<std::size_t> history_;
    std::size_t components_;
};

}  // namespace cp
#endif
