// SPDX-License-Identifier: MIT
#include <iostream>
#include <utility>
#include <vector>

#include "mathematics/impartial_games.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    if (!(std::cin >> n >> k)) return 0;
    std::vector<int> moves(k);
    for (int& move : moves) std::cin >> move;
    const auto wins = cp::subtraction_winners(n, std::move(moves));
    for (int i = 1; i <= n; ++i) std::cout << (wins[i] ? 'W' : 'L');
    std::cout << '\n';
}
