// SPDX-License-Identifier: MIT
#include <iostream>

#include "graphs/two_sat.hpp"

int main() {
    // True means morning. A and B need different slots, and A and C cannot both be in the morning.
    cp::TwoSat slots(3);
    const cp::TwoSat::Literal a{0}, b{1}, c{2};
    slots.add_clause(a, b);
    slots.add_clause(!a, !b);
    slots.add_clause(!a, !c);
    slots.force(a);

    const auto schedule = slots.solve();
    if (!schedule) {
        return 1;
    }
    constexpr char names[] = {'A', 'B', 'C'};
    for (std::size_t i = 0; i < schedule->size(); ++i) {
        std::cout << names[i] << ' ' << ((*schedule)[i] ? "morning" : "afternoon") << '\n';
    }
}
