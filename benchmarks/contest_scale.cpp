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

#include "data-structures/segment_tree.hpp"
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

struct Workload {
    std::string_view name;
    bool (*check)();
};

}  // namespace

int main(int argc, char** argv) {
    const Workload workloads[]{{"boundary", boundary}, {"text-index", text_index},
                               {"xor", xor_masks}, {"flow", flow}, {"dynamic-tree", dynamic_tree}};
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
