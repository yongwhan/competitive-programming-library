// SPDX-License-Identifier: MIT

#ifndef CP_FLOW_NETWORK_HPP
#define CP_FLOW_NETWORK_HPP

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <vector>

namespace cp {

class FlowNetwork {
public:
    explicit FlowNetwork(std::size_t vertices) : graph_(vertices) {}

    void add_arc(std::size_t from, std::size_t to, std::uint64_t capacity) {
        assert(from < graph_.size() && to < graph_.size());
        // A self-loop cannot carry any net source-to-sink flow.
        if (from == to) {
            return;
        }
        const auto forward = graph_[from].size();
        const auto reverse = graph_[to].size();
        graph_[from].push_back({to, reverse, capacity});
        graph_[to].push_back({from, forward, 0});
    }

    // Sends additional flow through the current residual network using Dinic's algorithm.
    // Repeated calls with the same terminals resume from the residual state.
    std::uint64_t send(std::size_t source, std::size_t sink,
                       std::uint64_t limit = std::numeric_limits<std::uint64_t>::max()) {
        assert(source < graph_.size() && sink < graph_.size() && source != sink);
        std::uint64_t total = 0;
        std::vector<std::size_t> level(graph_.size());
        std::vector<std::size_t> next(graph_.size());
        while (total < limit && build_levels(source, sink, level)) {
            std::fill(next.begin(), next.end(), 0);
            while (total < limit) {
                const auto pushed = send_on_levels(source, sink, limit - total, level, next);
                if (pushed == 0) {
                    break;
                }
                total += pushed;
            }
        }
        return total;
    }

private:
    struct Arc {
        std::size_t to;
        std::size_t reverse;
        std::uint64_t capacity;
    };

    bool build_levels(std::size_t source, std::size_t sink, std::vector<std::size_t>& level) const {
        const auto unseen = graph_.size();
        std::fill(level.begin(), level.end(), unseen);
        std::queue<std::size_t> ready;
        ready.push(source);
        level[source] = 0;
        while (!ready.empty()) {
            const auto vertex = ready.front();
            ready.pop();
            for (const auto& arc : graph_[vertex]) {
                if (arc.capacity > 0 && level[arc.to] == unseen) {
                    level[arc.to] = level[vertex] + 1;
                    ready.push(arc.to);
                }
            }
        }
        return level[sink] != unseen;
    }

    std::uint64_t send_on_levels(std::size_t vertex, std::size_t sink, std::uint64_t limit,
                                 const std::vector<std::size_t>& level,
                                 std::vector<std::size_t>& next) {
        if (vertex == sink) {
            return limit;
        }
        for (auto& index = next[vertex]; index < graph_[vertex].size(); ++index) {
            auto& arc = graph_[vertex][index];
            if (arc.capacity == 0 || level[arc.to] != level[vertex] + 1) {
                continue;
            }
            const auto pushed = send_on_levels(arc.to, sink, std::min(limit, arc.capacity), level, next);
            if (pushed != 0) {
                arc.capacity -= pushed;
                graph_[arc.to][arc.reverse].capacity += pushed;
                return pushed;
            }
        }
        return 0;
    }

    std::vector<std::vector<Arc>> graph_;
};

}  // namespace cp

#endif
