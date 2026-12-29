#pragma once
#include "cht_reference.h"

namespace course_ref {

// Input magnitude <= 10,000, length <= 200,000. Calls visit(layer, end,
// value, parent) for each reachable state. Layer zero has only (0, 0).
template<class Visit>
void signed_square_layers(const std::vector<int>& input, int groups, Visit visit) {
    int n = static_cast<int>(input.size());
    assert(groups >= 1 && groups <= n);
    std::vector<long long> prefix(n + 1);
    for (int i = 1; i <= n; ++i) prefix[i] = prefix[i - 1] + input[i - 1];
    std::vector<long long> previous(n + 1), current(n + 1);
    for (int layer = 1; layer <= groups; ++layer) {
        DiscreteLiChaoMin hull(prefix);
        for (int i = layer; i <= n; ++i) {
            int j = i - 1;
            long long s = prefix[j];
            if (layer > 1 || j == 0)
                hull.add(-2 * s, previous[j] + s * s, j);
            auto [value, parent] = hull.query_choice(prefix[i]);
            current[i] = value + prefix[i] * prefix[i];
            visit(layer, i, current[i], parent);
        }
        previous.swap(current);
    }
}

}  // namespace course_ref
