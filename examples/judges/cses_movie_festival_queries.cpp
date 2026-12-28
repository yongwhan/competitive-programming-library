// SPDX-License-Identifier: MIT
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

#include "graphs/functional_graph.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    using Film = std::pair<int, int>;
    std::vector<Film> films(n);
    for (auto& [start, finish] : films) std::cin >> start >> finish;
    std::sort(films.begin(), films.end());

    std::vector<int> earliest(n + 1, n);
    std::vector<int> finish(n + 1, std::numeric_limits<int>::max());
    for (int i = n; i-- > 0;) {
        finish[i] = films[i].second;
        earliest[i] = finish[i] <= finish[earliest[i + 1]] ? i : earliest[i + 1];
    }
    const auto first_available = [&](int time) {
        const auto first = std::lower_bound(films.begin(), films.end(), Film{time, 0});
        return earliest[first - films.begin()];
    };
    std::vector<int> successor(n + 1, n);
    for (int i = 0; i < n; ++i) successor[i] = first_available(finish[i]);

    const cp::FunctionalGraph schedules(std::move(successor));
    while (q--) {
        int arrival, departure;
        std::cin >> arrival >> departure;
        const auto first = first_available(arrival);
        if (finish[first] > departure) {
            std::cout << "0\n";
        } else {
            std::cout << 1 + schedules.tail_steps_while(first, [&](int i) {
                return finish[i] <= departure;
            }) << '\n';
        }
    }
}
