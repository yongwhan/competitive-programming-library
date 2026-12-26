// SPDX-License-Identifier: MIT
#ifndef CP_FLOW_DECOMPOSITION_HPP
#define CP_FLOW_DECOMPOSITION_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

struct FlowArc {
    std::size_t from, to;
    std::uint64_t flow;
};

struct FlowPiece {
    std::uint64_t amount;
    std::vector<std::size_t> arcs;  // Input arc indices, in traversal order.
};

struct FlowDecomposition {
    std::vector<FlowPiece> paths;
    std::vector<FlowPiece> cycles;
};

// Decompose a feasible integral source-to-sink flow, including any circulation.
inline FlowDecomposition decompose_flow(std::size_t vertices, const std::vector<FlowArc>& arcs,
                                        std::size_t source, std::size_t sink) {
    if (source >= vertices || sink >= vertices || source == sink) {
        throw std::invalid_argument("flow decomposition requires distinct valid terminals");
    }
    std::vector<std::vector<std::size_t>> outgoing(vertices);
    std::vector<std::uint64_t> incoming_flow(vertices), outgoing_flow(vertices), remaining;
    remaining.reserve(arcs.size() + 1);
    const auto add_flow = [](std::uint64_t& total, std::uint64_t amount) {
        if (total > std::numeric_limits<std::uint64_t>::max() - amount) {
            throw std::overflow_error("flow decomposition incident total exceeds uint64_t");
        }
        total += amount;
    };
    for (std::size_t i = 0; i < arcs.size(); ++i) {
        const auto& [from, to, flow] = arcs[i];
        if (from >= vertices || to >= vertices) {
            throw std::invalid_argument("flow decomposition endpoint out of range");
        }
        remaining.push_back(flow);
        if (flow != 0) {
            outgoing[from].push_back(i);
            add_flow(outgoing_flow[from], flow);
            add_flow(incoming_flow[to], flow);
        }
    }
    if (outgoing_flow[source] < incoming_flow[source] || incoming_flow[sink] < outgoing_flow[sink] ||
        outgoing_flow[source] - incoming_flow[source] != incoming_flow[sink] - outgoing_flow[sink]) {
        throw std::invalid_argument("flow decomposition terminal balances disagree");
    }
    for (std::size_t v = 0; v < vertices; ++v) {
        if (v != source && v != sink && incoming_flow[v] != outgoing_flow[v]) {
            throw std::invalid_argument("flow decomposition requires flow conservation");
        }
    }

    // A synthetic sink-to-source arc turns the entire flow into a circulation.
    const auto closing_arc = arcs.size();
    const auto value = outgoing_flow[source] - incoming_flow[source];
    if (value != 0) {
        outgoing[sink].push_back(closing_arc);
        remaining.push_back(value);
    }

    FlowDecomposition result;
    std::vector<std::size_t> cursor(vertices), position(vertices, vertices);
    std::vector<std::size_t> walk_vertices, walk_arcs;
    for (std::size_t start = 0; start < vertices; ++start) {
        walk_vertices.push_back(start);
        position[start] = 0;
        while (true) {
            const auto from = walk_vertices.back();
            auto& next = cursor[from];
            while (next < outgoing[from].size() && remaining[outgoing[from][next]] == 0) {
                ++next;
            }
            if (next == outgoing[from].size()) {
                // Conservation forces a remaining exit whenever the walk has an incoming arc.
                break;
            }
            const auto arc = outgoing[from][next];
            const auto to = arc == closing_arc ? source : arcs[arc].to;
            walk_arcs.push_back(arc);
            if (position[to] == vertices) {
                position[to] = walk_vertices.size();
                walk_vertices.push_back(to);
                continue;
            }

            const auto first = position[to];
            auto bottleneck = first;
            for (std::size_t i = first + 1; i < walk_arcs.size(); ++i) {
                if (remaining[walk_arcs[i]] < remaining[walk_arcs[bottleneck]]) {
                    bottleneck = i;
                }
            }
            const auto amount = remaining[walk_arcs[bottleneck]];
            FlowPiece piece{amount, {}};
            for (std::size_t i = first; i < walk_arcs.size(); ++i) {
                remaining[walk_arcs[i]] -= amount;
                piece.arcs.push_back(walk_arcs[i]);
            }

            const auto closing = std::find(piece.arcs.begin(), piece.arcs.end(), closing_arc);
            if (closing != piece.arcs.end()) {
                std::rotate(piece.arcs.begin(), std::next(closing), piece.arcs.end());
                piece.arcs.pop_back();
                result.paths.push_back(std::move(piece));
            } else {
                result.cycles.push_back(std::move(piece));
            }

            // The prefix up to the first exhausted arc still has positive flow.
            while (walk_vertices.size() > bottleneck + 1) {
                position[walk_vertices.back()] = vertices;
                walk_vertices.pop_back();
            }
            walk_arcs.resize(bottleneck);
        }
        position[start] = vertices;
        walk_vertices.clear();
    }
    return result;
}

}  // namespace cp
#endif
