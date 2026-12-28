// SPDX-License-Identifier: MIT
#ifndef CP_PRINT_FLOW_NETWORK_HPP
#define CP_PRINT_FLOW_NETWORK_HPP
#include "../notation.hpp"
#include <vector>
#include "graphs/dinic_flow.hpp"

namespace cp {
using Flags = std::vector<bool>;

struct FlowNetwork : DinicFlow {
    using DinicFlow::DinicFlow;

    Flags residual_reachable(int s) const {
        auto d = levels(s);
        Flags reached(d.size());
        CP_FOR(i,d.size()) reached[i] = d[i] >= 0;
        return reached;
    }
};
} // namespace cp
#endif
