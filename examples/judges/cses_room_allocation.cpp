// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <vector>

#include "sorting-searching/scheduling.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<cp::TimeInterval> bookings(n);
    for (auto& [begin, end] : bookings) std::cin >> begin >> end;
    const auto assignment = cp::assign_closed_intervals(bookings);
    std::cout << assignment.room_count << '\n';
    for (std::size_t i = 0; i < n; ++i) {
        std::cout << assignment.rooms[i] << (i + 1 == n ? '\n' : ' ');
    }
}
