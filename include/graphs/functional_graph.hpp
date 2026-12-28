// SPDX-License-Identifier: MIT
#ifndef CP_FUNCTIONAL_GRAPH_HPP
#define CP_FUNCTIONAL_GRAPH_HPP

#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

class FunctionalGraph {
public:
    explicit FunctionalGraph(std::vector<int> successor) {
        if (successor.size() > static_cast<std::size_t>(std::numeric_limits<int>::max())) {
            throw std::length_error("too many functional graph vertices");
        }
        const int n = static_cast<int>(successor.size());
        depth_.resize(n);
        entry_.resize(n);
        component_.assign(n, -1);
        position_.resize(n);
        std::vector<int> indegree(n);
        for (int to : successor) {
            if (to < 0 || to >= n) {
                throw std::out_of_range("functional graph successor out of range");
            }
            ++indegree[to];
        }
        std::vector<int> peeled;
        peeled.reserve(n);
        for (int v = 0; v < n; ++v) {
            if (indegree[v] == 0) {
                peeled.push_back(v);
            }
        }
        for (std::size_t i = 0; i < peeled.size(); ++i) {
            const int to = successor[peeled[i]];
            if (--indegree[to] == 0) {
                peeled.push_back(to);
            }
        }

        for (int v = 0; v < n; ++v) {
            if (indegree[v] == 0 || component_[v] != -1) {
                continue;
            }
            const int id = static_cast<int>(cycle_offsets_.size()) - 1;
            int u = v;
            do {
                component_[u] = id;
                entry_[u] = u;
                position_[u] = static_cast<int>(cycle_vertices_.size()) - cycle_offsets_.back();
                cycle_vertices_.push_back(u);
                u = successor[u];
            } while (u != v);
            cycle_offsets_.push_back(static_cast<int>(cycle_vertices_.size()));
        }
        int max_depth = 0;
        for (auto it = peeled.rbegin(); it != peeled.rend(); ++it) {
            const int v = *it;
            const int to = successor[v];
            depth_[v] = depth_[to] + 1;
            entry_[v] = entry_[to];
            component_[v] = component_[to];
            if (depth_[v] > max_depth) {
                max_depth = depth_[v];
            }
        }

        if (max_depth > 0) {
            jumps_.push_back(std::move(successor));
            for (int remaining = max_depth / 2; remaining > 0; remaining /= 2) {
                const auto& previous = jumps_.back();
                std::vector<int> next(n);
                for (int v = 0; v < n; ++v) {
                    next[v] = previous[previous[v]];
                }
                jumps_.push_back(std::move(next));
            }
        }
    }

    int jump(int v, std::uint64_t steps) const {
        check_vertex(v);
        if (steps < static_cast<std::uint64_t>(depth_[v])) {
            return jump_in_tail(v, static_cast<int>(steps));
        }
        const int id = component_[v];
        const auto length = static_cast<std::uint64_t>(cycle_length(id));
        const auto offset = (position_[entry_[v]] + (steps - depth_[v]) % length) % length;
        return cycle_vertices_[cycle_offsets_[id] + offset];
    }

    // Count accepted successor steps through the tail, including its cycle entry.
    // accept must hold on a prefix of this walk. If it rejects v, return zero.
    template<class Predicate>
    int tail_steps_while(int v, Predicate accept) const {
        check_vertex(v);
        if (!accept(v)) {
            return 0;
        }
        int steps = 0;
        for (auto bit = jumps_.size(); bit-- > 0;) {
            const auto length = static_cast<int>(std::uint64_t{1} << bit);
            if (length <= depth_[v] && accept(jumps_[bit][v])) {
                v = jumps_[bit][v];
                steps += length;
            }
        }
        return steps;
    }

    // Return the first visit to the destination, or -1 if unreachable.
    int distance(int from, int to) const {
        check_vertex(from);
        check_vertex(to);
        if (component_[from] != component_[to] || depth_[from] < depth_[to]) {
            return -1;
        }
        const int tail = depth_[from] - depth_[to];
        if (depth_[to] > 0) {
            return jump_in_tail(from, tail) == to ? tail : -1;
        }
        const int offset = position_[to] - position_[entry_[from]];
        return tail + (offset < 0 ? offset + cycle_length(component_[from]) : offset);
    }

    int orbit_size(int v) const {
        check_vertex(v);
        return depth_[v] + cycle_length(component_[v]);
    }

private:
    int cycle_length(int id) const {
        return cycle_offsets_[id + 1] - cycle_offsets_[id];
    }

    int jump_in_tail(int v, int steps) const {
        for (std::size_t bit = 0; steps > 0; ++bit, steps /= 2) {
            if (steps % 2 != 0) {
                v = jumps_[bit][v];
            }
        }
        return v;
    }

    void check_vertex(int v) const {
        if (v < 0 || static_cast<std::size_t>(v) >= depth_.size()) {
            throw std::out_of_range("functional graph vertex out of range");
        }
    }

    std::vector<int> depth_, entry_, component_, position_;
    std::vector<int> cycle_offsets_{0}, cycle_vertices_;
    std::vector<std::vector<int>> jumps_;
};

}  // namespace cp
#endif
