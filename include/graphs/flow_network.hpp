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
    struct ArcHandle {
        std::size_t from, index;
    };

    explicit FlowNetwork(std::size_t vertices) : graph_(vertices) {}

    ArcHandle add_arc(std::size_t from, std::size_t to, std::uint64_t capacity) {
        assert(from < graph_.size() && to < graph_.size());
        // A self-loop cannot carry any net source-to-sink flow.
        if (from == to) {
            return {from, std::numeric_limits<std::size_t>::max()};
        }
        const auto forward = graph_[from].size();
        const auto reverse = graph_[to].size();
        graph_[from].push_back({to, reverse, capacity});
        graph_[to].push_back({from, forward, 0});
        return {from, forward};
    }

    // Net flow on the original directed arc. The handle belongs to this network.
    std::uint64_t flow_on(ArcHandle handle) const {
        assert(handle.from < graph_.size());
        if (handle.index == std::numeric_limits<std::size_t>::max()) {
            return 0;
        }
        assert(handle.index < graph_[handle.from].size());
        const auto& arc = graph_[handle.from][handle.index];
        return graph_[arc.to][arc.reverse].capacity;
    }

    // Sends additional flow through the current residual network using Dinic's algorithm.
    // Repeated calls with the same terminals resume from the residual state.
    std::uint64_t send(std::size_t source, std::size_t sink,
                       std::uint64_t limit = std::numeric_limits<std::uint64_t>::max()) {
        assert(source < graph_.size() && sink < graph_.size() && source != sink);
        std::uint64_t total = 0;
        std::vector<std::size_t> level(graph_.size());
        std::vector<std::size_t> next(graph_.size());
        std::vector<Step> path;
        path.reserve(graph_.size());
        while (total < limit) {
            build_levels(source, level);
            if (level[sink] == graph_.size()) {
                break;
            }
            std::fill(next.begin(), next.end(), 0);
            while (total < limit) {
                const auto pushed = send_on_levels(source, sink, limit - total, level, next, path);
                if (pushed == 0) {
                    break;
                }
                total += pushed;
            }
        }
        return total;
    }

    // After an unrestricted max flow, this marks the source side of a minimum cut.
    std::vector<bool> residual_reachable(std::size_t source) const {
        assert(source < graph_.size());
        std::vector<std::size_t> level(graph_.size());
        build_levels(source, level);
        std::vector<bool> reached(graph_.size());
        for (std::size_t vertex = 0; vertex < level.size(); ++vertex) {
            reached[vertex] = level[vertex] != graph_.size();
        }
        return reached;
    }

private:
    struct Step {
        std::size_t vertex;
        std::uint64_t available;
    };

    struct Arc {
        std::size_t to;
        std::size_t reverse;
        std::uint64_t capacity;
    };

    void build_levels(std::size_t source, std::vector<std::size_t>& level) const {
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
    }

    std::uint64_t send_on_levels(std::size_t source, std::size_t sink, std::uint64_t limit,
                                 const std::vector<std::size_t>& level,
                                 std::vector<std::size_t>& next, std::vector<Step>& path) {
        path.clear();
        path.push_back({source, limit});
        while (!path.empty()) {
            const auto [vertex, available] = path.back();
            if (vertex == sink) {
                path.pop_back();
                for (const auto& step : path) {
                    auto& arc = graph_[step.vertex][next[step.vertex]];
                    arc.capacity -= available;
                    graph_[arc.to][arc.reverse].capacity += available;
                }
                return available;
            }

            auto& index = next[vertex];
            for (; index < graph_[vertex].size(); ++index) {
                const auto& arc = graph_[vertex][index];
                if (arc.capacity > 0 && level[arc.to] == level[vertex] + 1) {
                    path.push_back({arc.to, std::min(available, arc.capacity)});
                    break;
                }
            }
            if (index == graph_[vertex].size()) {
                path.pop_back();
                if (!path.empty()) {
                    // The child has no route to the sink on this level graph.
                    ++next[path.back().vertex];
                }
            }
        }
        return 0;
    }

    std::vector<std::vector<Arc>> graph_;
};

}  // namespace cp

#endif
