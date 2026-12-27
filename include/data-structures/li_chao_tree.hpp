// SPDX-License-Identifier: MIT
#ifndef CP_LI_CHAO_TREE_HPP
#define CP_LI_CHAO_TREE_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace cp {

struct AffineLine {
    std::int64_t slope, intercept;
    std::int64_t evaluate(std::int64_t x) const { return slope * x + intercept; }
};

// Minimum envelope over a fixed discrete set of query coordinates.
class LiChaoTree {
public:
    explicit LiChaoTree(std::vector<std::int64_t> coordinates) : xs_(std::move(coordinates)) {
        std::sort(xs_.begin(), xs_.end());
        xs_.erase(std::unique(xs_.begin(), xs_.end()), xs_.end());
        nodes_.resize(4 * xs_.size());
    }

    void add_line(AffineLine line) {
        if (!xs_.empty()) {
            insert(1, 0, xs_.size(), line);
        }
    }

    void add_segment(std::int64_t left, std::int64_t right, AffineLine line) {
        assert(left <= right);
        const auto low = rank(left);
        const auto high = rank(right);
        if (low < high) {
            insert_segment(1, 0, xs_.size(), low, high, line);
        }
    }

    std::optional<std::int64_t> minimum(std::int64_t x) const {
        const auto position = rank(x);
        if (position == xs_.size() || xs_[position] != x) {
            return std::nullopt;
        }
        std::optional<std::int64_t> best;
        std::size_t node = 1, begin = 0, end = xs_.size();
        for (;;) {
            if (const auto& line = nodes_[node]) {
                const auto value = line->evaluate(x);
                if (!best || value < *best) {
                    best = value;
                }
            }
            if (end - begin == 1) {
                return best;
            }
            const auto mid = begin + (end - begin) / 2;
            if (position < mid) {
                node *= 2;
                end = mid;
            } else {
                node = 2 * node + 1;
                begin = mid;
            }
        }
    }

private:
    std::size_t rank(std::int64_t x) const {
        return static_cast<std::size_t>(std::lower_bound(xs_.begin(), xs_.end(), x) - xs_.begin());
    }

    void insert(std::size_t node, std::size_t begin, std::size_t end, AffineLine incoming) {
        auto& stored = nodes_[node];
        if (!stored) {
            stored = incoming;
            return;
        }
        if (stored->slope == incoming.slope) {
            if (incoming.intercept < stored->intercept) {
                stored = incoming;
            }
            return;
        }

        const auto mid = begin + (end - begin) / 2;
        const bool better_left = incoming.evaluate(xs_[begin]) < stored->evaluate(xs_[begin]);
        const bool better_mid = incoming.evaluate(xs_[mid]) < stored->evaluate(xs_[mid]);
        if (better_mid) {
            std::swap(*stored, incoming);
        }
        if (end - begin == 1) {
            return;
        }
        if (better_left != better_mid) {
            insert(2 * node, begin, mid, incoming);
        } else {
            insert(2 * node + 1, mid, end, incoming);
        }
    }

    void insert_segment(std::size_t node, std::size_t begin, std::size_t end,
                        std::size_t low, std::size_t high, AffineLine line) {
        if (low <= begin && end <= high) {
            insert(node, begin, end, line);
            return;
        }
        const auto mid = begin + (end - begin) / 2;
        if (low < mid) {
            insert_segment(2 * node, begin, mid, low, high, line);
        }
        if (mid < high) {
            insert_segment(2 * node + 1, mid, end, low, high, line);
        }
    }

    std::vector<std::int64_t> xs_;
    std::vector<std::optional<AffineLine>> nodes_;
};

}  // namespace cp
#endif
