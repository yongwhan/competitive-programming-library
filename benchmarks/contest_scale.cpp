// SPDX-License-Identifier: MIT
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "data-structures/disjoint_set.hpp"
#include "data-structures/persistent_lazy_segment_tree.hpp"
#include "data-structures/segment_tree.hpp"
#include "data-structures/static_range_minimum.hpp"
#include "geometry/convex_hull.hpp"
#include "geometry/delaunay.hpp"
#include "geometry/manhattan_spanning_tree.hpp"
#include "graphs/floyd_warshall.hpp"
#include "graphs/hopcroft_karp.hpp"
#include "graphs/shortest_paths.hpp"
#include "graphs/unweighted_graph.hpp"
#include "strings/suffix_array.hpp"
#include "graphs/flow_network.hpp"
#include "numerical-algorithms/bitwise_convolution.hpp"
#include "strings/suffix_automaton.hpp"
#include "trees/link_cut_tree.hpp"

namespace {

bool boundary() {
    constexpr int size = 200000;
    std::vector<int> values(size);
    std::iota(values.begin(), values.end(), 0);
    const auto maximum = [](int a, int b) { return std::max(a, b); };
    cp::SegmentTree tree(values, -1, maximum);
    for (int i = 0; i < size / 2; ++i) {
        tree.set(static_cast<std::size_t>(i), size + i);
        const int threshold = size / 2 + i;
        if (tree.max_right(size / 2, [threshold](int value) { return value < threshold; }) !=
            static_cast<std::size_t>(threshold)) {
            return false;
        }
    }
    return true;
}

bool text_index() {
    std::mt19937 random(14);
    std::string text(100000, 'a');
    for (auto& ch : text) {
        ch = (random() % 2 == 0) ? 'a' : 'b';
    }
    const auto a = static_cast<std::size_t>(std::count(text.begin(), text.end(), 'a'));
    const cp::SuffixAutomaton index(text);
    for (std::size_t i = 0; i < 500000; ++i) {
        const bool even = (i % 2 == 0);
        if (index.count_occurrences(even ? "a" : "b") != (even ? a : text.size() - a)) {
            return false;
        }
    }
    return true;
}

bool xor_masks() {
    constexpr std::size_t size = std::size_t{1} << 20;
    constexpr std::size_t mask = 731839;
    std::vector<std::uint32_t> a(size), b(size);
    for (std::size_t i = 0; i < size; ++i) {
        a[i] = static_cast<std::uint32_t>(i % 1000);
    }
    b[mask] = 7;
    const auto result = cp::bitwise_convolution(a, std::move(b), cp::BitwiseConvolution::Xor);
    for (std::size_t i = 0; i < size; ++i) {
        if (result[i] != 7 * a[i ^ mask]) {
            return false;
        }
    }
    return true;
}

bool flow() {
    constexpr std::size_t routes = 100000;
    const auto sink = routes + 1;
    cp::FlowNetwork network(sink + 1);
    std::uint64_t limit = 0;
    for (std::size_t i = 1; i <= routes; ++i) {
        const auto capacity = i % 7 + 1;
        network.add_arc(0, i, capacity);
        network.add_arc(i, sink, 2 * capacity);
        limit += capacity;
    }
    return network.send(0, sink) == limit && !network.residual_reachable(0)[sink];
}

bool deep_flow() {
    constexpr std::size_t sink = 150'000;
    constexpr std::size_t cut = sink / 2;
    cp::FlowNetwork network(sink + 1);
    for (std::size_t i = 0; i < sink; ++i) {
        network.add_arc(i, i + 1, i == cut ? 2 : 19);
        network.add_arc(i + 1, i, 30);
        network.add_arc(i, i + 1, i == cut ? 3 : 23);
    }
    const auto flow_value = network.send(0, sink);
    const auto reachable = network.residual_reachable(0);
    return flow_value == 5 &&
           static_cast<std::size_t>(std::count(reachable.begin(), reachable.end(), true)) == cut + 1 &&
           reachable[cut] && !reachable[cut + 1];
}

bool dynamic_tree() {
    constexpr std::size_t size = 100000;
    cp::LinkCutTree tree(std::vector<std::int64_t>(size, 1), std::int64_t{0}, std::plus<>{});
    for (std::size_t i = 1; i < size; ++i) {
        if (!tree.link(i - 1, i)) {
            return false;
        }
    }
    auto end = size - 1;
    const auto pivot = size / 2 - 1;
    for (std::size_t i = 0; i < 50000; ++i) {
        const auto start = end == size - 1 ? size / 2 : size - 1;
        if (!tree.cut(pivot, start) || !tree.link(pivot, end)) {
            return false;
        }
        end = start;
        if (tree.path_fold(0, end) != static_cast<std::int64_t>(size)) {
            return false;
        }
    }
    return true;
}

bool wide_bfs() {
    constexpr std::size_t count = 400'000;
    cp::AdjacencyList graph(count + 1);
    for (std::size_t i = 1; i < count; ++i) {
        graph[(i - 1) / 2].push_back(i);
    }
    const auto depth = cp::breadth_first_distances(graph, 0);
    for (std::size_t first = 0, last = 1, level = 0; first < count; ++level) {
        for (std::size_t vertex = first; vertex < last; ++vertex) {
            if (depth[vertex] != level) {
                return false;
            }
        }
        first = last;
        last = std::min(count, last * 2 + 1);
    }
    return !depth.back();
}

bool collinear_hull() {
    constexpr std::size_t count = 300'000;
    std::vector<cp::Point> points(count);
    for (std::size_t i = 0; i < count; ++i) {
        const auto x = static_cast<std::int64_t>(i % 150'000) - 75'000;
        points[i] = {x, 2 * x + 1};
    }
    std::mt19937 random(50017);
    std::shuffle(points.begin(), points.end(), random);
    const auto hull = cp::convex_hull(std::move(points));
    return hull == std::vector<cp::Point>{{-75'000, -149'999}, {74'999, 149'999}};
}

bool periodic_suffixes() {
    constexpr std::size_t count = 400'000;
    std::string text(count, 'a');
    for (std::size_t i = 1; i < count; i += 2) {
        text[i] = 'b';
    }
    const auto order = cp::suffix_array(text);
    const auto lcp = cp::longest_common_prefixes(text, order);
    for (std::size_t block = 0; block < 2; ++block) {
        for (std::size_t i = 0; i < count / 2; ++i) {
            const auto index = block * (count / 2) + i;
            if (order[index] != count - 2 - 2 * i + block) {
                return false;
            }
            if (i + 1 < count / 2 && lcp[index] != 2 * (i + 1) - block) {
                return false;
            }
        }
    }
    return lcp[count / 2 - 1] == 0;
}

bool long_shared_prefixes() {
    constexpr std::size_t run = 200'000;
    const auto text = std::string(run, 'a') + 'b' + std::string(run, 'a') + 'c';
    const auto order = cp::suffix_array(text);
    const auto lcp = cp::longest_common_prefixes(text, order);
    for (std::size_t i = 0; i < run; ++i) {
        if (order[2 * i] != i || order[2 * i + 1] != run + 1 + i ||
            lcp[2 * i] != run - i || lcp[2 * i + 1] != run - i - 1) {
            return false;
        }
    }
    return order[2 * run] == run && order[2 * run + 1] == 2 * run + 1 && lcp.back() == 0;
}

bool cocircular_grid() {
    constexpr std::int64_t side = 150;
    std::vector<cp::Point> points;
    for (std::int64_t x = 0; x < side; ++x) {
        for (std::int64_t y = 0; y < side; ++y) {
            points.push_back({x + 1'000'000, y - 1'000'000});
        }
    }
    std::mt19937 random(12809);
    std::shuffle(points.begin(), points.end(), random);
    const auto triangulation = cp::delaunay_triangulation(points);
    const auto triangles = static_cast<std::size_t>(2 * (side - 1) * (side - 1));
    if (triangulation.triangles.size() != triangles ||
        triangulation.edges.size() != points.size() + triangles - 1) {
        return false;
    }
    cp::DisjointSet connected(points.size());
    std::size_t unit_edges = 0;
    for (const auto& [a, b] : triangulation.edges) {
        const auto dx = points[a].x - points[b].x;
        const auto dy = points[a].y - points[b].y;
        if (dx * dx + dy * dy == 1 && connected.unite(a, b)) {
            ++unit_edges;
        }
    }
    return unit_edges == points.size() - 1;
}

bool equal_rmq() {
    constexpr std::size_t count = 500'000;
    const cp::StaticRangeMinimum table(std::vector<int>(count, 7));
    for (std::size_t i = 0; i < count; ++i) {
        if (table.argmin(i, count) != i || table.minimum(0, i + 1) != 7) {
            return false;
        }
    }
    return true;
}

bool dense_apsp() {
    constexpr std::size_t count = 500;
    std::vector<cp::BellmanFordEdge> edges;
    edges.reserve(count * (count - 1));
    for (std::size_t from = 0; from < count; ++from) {
        for (std::size_t to = from + 1; to < count; ++to) {
            const std::int64_t weight = to - from == 1 ? 1 : 1'000'000'000;
            edges.push_back({from, to, weight});
            edges.push_back({to, from, weight});
        }
    }

    const auto result = cp::floyd_warshall(count, edges);
    for (std::size_t from = 0; from < count; ++from) {
        for (std::size_t to = 0; to < count; ++to) {
            const auto expected = static_cast<std::int64_t>(std::max(from, to) - std::min(from, to));
            if (result.distance[from][to] != expected || result.negative_infinite[from][to]) {
                return false;
            }
        }
    }
    return true;
}

bool dominated_dijkstra() {
    constexpr std::size_t vertices = 200'000;
    std::vector<std::vector<cp::WeightedEdge>> graph(vertices);
    for (std::size_t v = 1; v < vertices; ++v) {
        graph[0].push_back({v,vertices+v});
        graph[v-1].push_back({v,1});
    }
    const auto distance = cp::shortest_paths(graph,0);
    for (std::size_t v = 0; v < vertices; ++v) {
        if (distance[v] != v) return false;
    }
    return true;
}

bool duplicate_matching() {
    constexpr std::size_t size = 100'000;
    cp::AdjacencyList graph(size);
    for (std::size_t u = 0; u < size; ++u) {
        auto v = u % (size/2);
        graph[u] = {v,v};
    }
    const auto matching = cp::hopcroft_karp(graph,size);
    if (matching.size != size/2) return false;
    for (std::size_t v = 0; v < size; ++v) {
        auto u = matching.right_to_left[v];
        if (v < size/2) {
            if (u >= size || u % (size/2) != v || matching.left_to_right[u] != v) return false;
        } else if (u != size) return false;
    }
    return true;
}

bool persistent_histories() {
    constexpr std::size_t size = 200'000, versions = 100'000;
    using Value = std::int64_t;
    const auto combine = [](Value x, Value y) { return x+y; };
    const auto map = [](Value add, Value sum, std::size_t length) {
        return sum+add*static_cast<Value>(length);
    };
    const auto compose = [](Value newer, Value older) { return newer+older; };
    cp::PersistentLazySegmentTree<Value,Value,decltype(combine),decltype(map),decltype(compose)>
        tree(std::vector<Value>(size,0),0,combine,map,compose);
    const auto original = tree.initial_root();
    const auto parent = tree.apply(original,0,size,3);
    constexpr std::size_t width = 301;
    std::vector<std::size_t> roots;
    roots.reserve(versions);
    for (std::size_t v = 0; v < versions; ++v) {
        auto start = 1 + v*127 % (size-width-1);
        roots.push_back(tree.apply(parent,start,start+width,static_cast<Value>(v+1)));
    }
    for (std::size_t v = 0; v < versions; ++v) {
        const Value expected = 3*static_cast<Value>(size) + static_cast<Value>(v+1)*static_cast<Value>(width);
        if (tree.fold(roots[v],0,size) != expected || tree.fold(roots[v],0,1) != 3) return false;
    }
    return tree.fold(original,0,size) == 0 && tree.fold(parent,0,size) == 3*static_cast<Value>(size);
}

bool grid_manhattan_mst() {
    constexpr std::int64_t rows = 400, columns = 500;
    std::vector<cp::Point> points;
    points.reserve(rows * columns);
    for (std::int64_t x = 0; x < rows; ++x) {
        for (std::int64_t y = 0; y < columns; ++y) {
            points.push_back({x, y});
        }
    }
    std::mt19937 random(748);
    std::shuffle(points.begin(), points.end(), random);
    const auto tree = cp::manhattan_spanning_tree(points);
    if (tree.size() != points.size() - 1) {
        return false;
    }
    cp::DisjointSet components(points.size());
    for (const auto& edge : tree) {
        if (edge.weight != 1 || !components.unite(edge.first, edge.second)) {
            return false;
        }
    }
    return true;
}

bool random_suffixes() {
    constexpr std::size_t size = 400'000;
    std::mt19937 random(107);
    std::string text(size, '\0');
    for (auto& byte : text) {
        byte = static_cast<char>(random() % 256);
    }
    const auto suffixes = cp::suffix_array(text);
    if (suffixes.size() != size) {
        return false;
    }
    std::vector<std::size_t> rank(size + 1, 0);
    for (std::size_t i = 0; i < size; ++i) {
        const auto offset = suffixes[i];
        if (offset >= size || rank[offset] != 0) {
            return false;
        }
        rank[offset] = i + 1;
    }
    for (std::size_t i = 1; i < size; ++i) {
        const auto a = suffixes[i - 1], b = suffixes[i];
        const auto first = static_cast<unsigned char>(text[a]), second = static_cast<unsigned char>(text[b]);
        if (first > second || (first == second && rank[a + 1] >= rank[b + 1])) {
            return false;
        }
    }
    return true;
}

struct Workload {
    std::string_view name;
    bool (*check)();
};

}  // namespace

int main(int argc, char** argv) {
    const Workload workloads[]{{"boundary", boundary}, {"text-index", text_index},
                               {"xor", xor_masks}, {"flow", flow}, {"dynamic-tree", dynamic_tree},
                               {"wide-bfs", wide_bfs}, {"collinear-hull", collinear_hull},
                               {"periodic-suffixes", periodic_suffixes}, {"equal-rmq", equal_rmq},
                               {"deep-flow", deep_flow}, {"long-shared-prefixes", long_shared_prefixes},
                               {"cocircular-grid", cocircular_grid}, {"dense-apsp", dense_apsp},
                               {"dominated-dijkstra", dominated_dijkstra}, {"duplicate-matching", duplicate_matching},
                               {"persistent-histories", persistent_histories},
                               {"grid-manhattan-mst", grid_manhattan_mst}, {"random-suffixes", random_suffixes}};
    if (argc > 2) {
        return 2;
    }
    bool ran = false;
    for (const auto& workload : workloads) {
        if (argc == 2 && workload.name != argv[1]) {
            continue;
        }
        const auto started = std::chrono::steady_clock::now();
        const bool valid = workload.check();
        const auto elapsed = std::chrono::duration<double, std::milli>(
            std::chrono::steady_clock::now() - started);
        if (!valid) {
            std::cerr << workload.name << " result mismatch\n";
            return 1;
        }
        std::cout << workload.name << ' ' << elapsed.count() << " ms\n";
        ran = true;
    }
    return ran ? 0 : 2;
}
