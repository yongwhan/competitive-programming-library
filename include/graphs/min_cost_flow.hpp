// SPDX-License-Identifier: MIT
#ifndef CP_MIN_COST_FLOW_HPP
#define CP_MIN_COST_FLOW_HPP

#include "graphs/flow_network.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

class MinCostFlow {
public:
    using Integer = std::int64_t;

    struct Result {
        std::vector<Integer> flow;       // In arc insertion order.
        std::vector<Integer> potential;  // Reduced cost is cost + potential[from] - potential[to].
    };

    explicit MinCostFlow(std::size_t vertices) : vertices_(vertices) {}

    std::size_t add_arc(std::size_t from, std::size_t to, Integer capacity, Integer cost) {
        assert(capacity >= 0);
        return add_arc(from, to, 0, capacity, cost);
    }

    std::size_t add_arc(std::size_t from, std::size_t to, Integer lower, Integer upper, Integer cost) {
        assert(from < vertices_ && to < vertices_ && lower <= upper);
        edges_.push_back({from, to, lower, upper, cost});
        return edges_.size() - 1;
    }

    // Net outgoing flow must equal supply at each vertex. Negative supply is demand.
    // Returns nullopt for infeasible bounds or supplies. Each call starts from scratch.
    std::optional<Result> solve(std::vector<Integer> supply) const {
        assert(supply.size() == vertices_);
        if (vertices_ >= static_cast<std::uintmax_t>(maximum)) {
            throw std::overflow_error("too many vertices to scale flow costs");
        }
        const auto scale = static_cast<Integer>(vertices_) + 1;
        Result result{std::vector<Integer>(edges_.size()), {}};
        Residual graph(vertices_);
        std::vector<std::size_t> forward(edges_.size());
        Integer epsilon = 1;

        for (std::size_t i = 0; i < edges_.size(); ++i) {
            const auto& edge = edges_[i];
            result.flow[i] = edge.lower;
            if (edge.from == edge.to) {
                // A loop does not affect balance, so choose its better bound directly.
                if (edge.cost < 0) {
                    result.flow[i] = edge.upper;
                }
                continue;
            }
            supply[edge.from] = subtract(supply[edge.from], edge.lower);
            supply[edge.to] = add(supply[edge.to], edge.lower);
            if (edge.lower == edge.upper) {
                continue;
            }
            const auto capacity = subtract(edge.upper, edge.lower);
            if (edge.cost > maximum / scale || edge.cost < -maximum / scale) {
                throw std::overflow_error("scaled flow cost is out of range");
            }
            const auto cost = edge.cost * scale;
            epsilon = std::max(epsilon, cost < 0 ? -cost : cost);
            const auto from_index = graph[edge.from].size();
            const auto to_index = graph[edge.to].size();
            forward[i] = from_index;
            graph[edge.from].push_back({edge.to, to_index, capacity, cost});
            graph[edge.to].push_back({edge.from, from_index, 0, -cost});
        }

        if (!feasible(graph, supply)) {
            return std::nullopt;
        }

        // Refine an epsilon-optimal pseudoflow until each residual reduced cost is at least -1.
        std::vector<Integer> price(vertices_);
        do {
            epsilon = epsilon / 2 + epsilon % 2;
            refine(graph, supply, price, epsilon);
        } while (epsilon > 1);

        for (std::size_t i = 0; i < edges_.size(); ++i) {
            const auto& edge = edges_[i];
            if (edge.from != edge.to && edge.lower != edge.upper) {
                const auto& arc = graph[edge.from][forward[i]];
                result.flow[i] = add(edge.lower, graph[arc.to][arc.reverse].capacity);
            }
        }
        result.potential = unscale_prices(graph, price, scale);
        return result;
    }

    std::optional<Result> send_exact(std::size_t source, std::size_t sink, Integer amount) const {
        assert(source < vertices_ && sink < vertices_ && source != sink && amount >= 0);
        std::vector<Integer> supply(vertices_);
        supply[source] = amount;
        supply[sink] = -amount;
        return solve(std::move(supply));
    }

    // Choose an accumulator in which each product and partial sum fits.
    template <class Total>
    Total total_cost(const Result& result) const {
        assert(result.flow.size() == edges_.size());
        Total total{};
        for (std::size_t i = 0; i < edges_.size(); ++i) {
            total += static_cast<Total>(result.flow[i]) * static_cast<Total>(edges_[i].cost);
        }
        return total;
    }

private:
    struct Edge {
        std::size_t from;
        std::size_t to;
        Integer lower;
        Integer upper;
        Integer cost;
    };

    struct Arc {
        std::size_t to;
        std::size_t reverse;
        Integer capacity;
        Integer cost;
    };

    using Residual = std::vector<std::vector<Arc>>;
    static constexpr Integer minimum = std::numeric_limits<Integer>::min();
    static constexpr Integer maximum = std::numeric_limits<Integer>::max();

    static Integer add(Integer a, Integer b) {
        if ((b > 0 && a > maximum - b) || (b < 0 && a < minimum - b)) {
            throw std::overflow_error("min-cost flow addition overflow");
        }
        return a + b;
    }

    static Integer subtract(Integer a, Integer b) {
        if ((b > 0 && a < minimum + b) || (b < 0 && a > maximum + b)) {
            throw std::overflow_error("min-cost flow subtraction overflow");
        }
        return a - b;
    }

    static bool feasible(const Residual& graph, const std::vector<Integer>& excess) {
        Integer positive = 0;
        Integer negative = 0;
        for (const auto amount : excess) {
            if (amount > 0) {
                positive = add(positive, amount);
            } else {
                negative = subtract(negative, amount);
            }
        }
        if (positive != negative || positive == 0) {
            return positive == negative;
        }

        const auto source = graph.size();
        const auto sink = source + 1;
        FlowNetwork network(sink + 1);
        for (std::size_t vertex = 0; vertex < graph.size(); ++vertex) {
            if (excess[vertex] > 0) {
                network.add_arc(source, vertex, static_cast<std::uint64_t>(excess[vertex]));
            } else if (excess[vertex] < 0) {
                network.add_arc(vertex, sink, static_cast<std::uint64_t>(-excess[vertex]));
            }
            for (const auto& arc : graph[vertex]) {
                if (arc.capacity > 0) {
                    network.add_arc(vertex, arc.to, static_cast<std::uint64_t>(arc.capacity));
                }
            }
        }
        return network.send(source, sink, static_cast<std::uint64_t>(positive)) ==
               static_cast<std::uint64_t>(positive);
    }

    static Integer reduced_cost(std::size_t from, const Arc& arc, const std::vector<Integer>& price) {
        return add(arc.cost, subtract(price[from], price[arc.to]));
    }

    static void push(Residual& graph, std::vector<Integer>& excess,
                     std::size_t from, Arc& arc, Integer amount) {
        excess[from] = subtract(excess[from], amount);
        excess[arc.to] = add(excess[arc.to], amount);
        arc.capacity -= amount;
        graph[arc.to][arc.reverse].capacity += amount;
    }

    static void refine(Residual& graph, std::vector<Integer>& excess,
                       std::vector<Integer>& price, Integer epsilon) {
        const auto vertices = graph.size();
        for (std::size_t vertex = 0; vertex < vertices; ++vertex) {
            for (auto& arc : graph[vertex]) {
                if (arc.capacity > 0 && reduced_cost(vertex, arc, price) < 0) {
                    push(graph, excess, vertex, arc, arc.capacity);
                }
            }
        }

        std::vector<std::size_t> active;
        std::vector<std::size_t> next(vertices);
        for (std::size_t vertex = 0; vertex < vertices; ++vertex) {
            if (excess[vertex] > 0) {
                active.push_back(vertex);
            }
        }
        while (!active.empty()) {
            const auto vertex = active.back();
            active.pop_back();
            while (excess[vertex] > 0) {
                auto& index = next[vertex];
                if (index == graph[vertex].size()) {
                    Integer best = maximum;
                    for (const auto& arc : graph[vertex]) {
                        if (arc.capacity > 0) {
                            best = std::min(best, reduced_cost(vertex, arc, price));
                        }
                    }
                    // Feasibility ensures an excess vertex has a residual path to a deficit.
                    price[vertex] = subtract(price[vertex], add(best, epsilon));
                    index = 0;
                    continue;
                }
                auto& arc = graph[vertex][index];
                if (arc.capacity == 0 || reduced_cost(vertex, arc, price) >= 0) {
                    ++index;
                    continue;
                }
                const auto before = excess[arc.to];
                push(graph, excess, vertex, arc, std::min(excess[vertex], arc.capacity));
                if (before <= 0 && excess[arc.to] > 0) {
                    active.push_back(arc.to);
                }
            }
        }
    }

    static std::vector<Integer> unscale_prices(const Residual& graph,
                                               const std::vector<Integer>& price, Integer scale) {
        const auto residue = [scale](Integer value) {
            const auto rem = value % scale;
            return rem < 0 ? rem + scale : rem;
        };

        // Floor((price + shift) / scale) preserves every nonnegative reduced cost.
        // A reduced cost of -1 can forbid one shift per tail vertex. With V+1
        // shifts there is always one that preserves those residual inequalities too.
        std::vector<bool> forbidden(static_cast<std::size_t>(scale));
        for (std::size_t vertex = 0; vertex < graph.size(); ++vertex) {
            for (const auto& arc : graph[vertex]) {
                if (arc.capacity > 0 && reduced_cost(vertex, arc, price) == -1) {
                    forbidden[static_cast<std::size_t>(scale - 1 - residue(price[vertex]))] = true;
                    break;
                }
            }
        }
        const auto shift = static_cast<Integer>(
            std::find(forbidden.begin(), forbidden.end(), false) - forbidden.begin());
        std::vector<Integer> potential(graph.size());
        for (std::size_t vertex = 0; vertex < graph.size(); ++vertex) {
            auto quotient = price[vertex] / scale;
            if (price[vertex] % scale < 0) {
                --quotient;
            }
            potential[vertex] = quotient + (residue(price[vertex]) >= scale - shift ? 1 : 0);
        }
        return potential;
    }

    std::size_t vertices_;
    std::vector<Edge> edges_;
};

}  // namespace cp
#endif
