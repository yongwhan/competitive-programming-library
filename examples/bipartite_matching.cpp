// SPDX-License-Identifier: MIT

#include <iostream>

#include "graphs/flow_network.hpp"

int main() {
    constexpr std::size_t source = 0;
    constexpr std::size_t sink = 5;
    cp::FlowNetwork matching(6);
    for (std::size_t vertex : {1, 2}) {
        matching.add_arc(source, vertex, 1);
    }
    for (std::size_t vertex : {3, 4}) {
        matching.add_arc(vertex, sink, 1);
    }

    // Left vertex 2 can use only 3, so a maximum matching must pair 1 with 4.
    matching.add_arc(1, 3, 1);
    matching.add_arc(1, 4, 1);
    matching.add_arc(2, 3, 1);
    std::cout << matching.send(source, sink) << '\n';
}
