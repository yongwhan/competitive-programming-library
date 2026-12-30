// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdint>
#include <limits>

#include "graphs/min_cost_max_flow.hpp"

void test_cost_flow() {
    cp::MinCostMaxFlow graph(4);
    graph.add_arc(0,1,1,-5);
    graph.add_arc(0,2,2,1);
    graph.add_arc(1,3,1,2);
    graph.add_arc(2,3,2,3);
    auto first = graph.send(0,3,2);
    assert(first && first->flow == 2 && first->cost == 1);
    auto rest = graph.send(0,3,2);
    assert(rest && rest->flow == 1 && rest->cost == 4);

    cp::MinCostMaxFlow reroute(6);
    reroute.add_arc(0,1,1,0);
    reroute.add_arc(0,2,1,0);
    reroute.add_arc(1,3,1,1);
    reroute.add_arc(1,4,1,3);
    reroute.add_arc(2,3,1,2);
    reroute.add_arc(3,5,1,0);
    reroute.add_arc(4,5,1,0);
    const auto reassigned = reroute.send(0,5,2);
    assert(reassigned && reassigned->flow == 2 && reassigned->cost == 5);

    cp::MinCostMaxFlow cycle(3);
    cycle.add_arc(1,2,1,-2);
    cycle.add_arc(2,1,1,1);
    assert(!cycle.send(0,2,1));

    const auto maximum = std::numeric_limits<std::int64_t>::max();
    cp::MinCostMaxFlow upper_limit(3);
    upper_limit.add_arc(0,1,1,maximum - 1);
    upper_limit.add_arc(1,2,1,1);
    const auto upper = upper_limit.send(0,2,1);
    assert(upper && upper->flow == 1 && upper->cost == maximum);
    const auto exhausted = upper_limit.send(0,2,1);
    assert(exhausted && exhausted->flow == 0 && exhausted->cost == 0);

    cp::MinCostMaxFlow lower_limit(3);
    lower_limit.add_arc(0,1,1,-maximum);
    lower_limit.add_arc(1,2,1,-1);
    const auto lower = lower_limit.send(0,2,1);
    assert(lower && lower->flow == 1 && lower->cost == std::numeric_limits<std::int64_t>::min());
}

int main() {
    test_cost_flow();
}
