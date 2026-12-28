// SPDX-License-Identifier: MIT
#include <iomanip>
#include <cmath>
#include <iostream>
#include <vector>

#include "mathematics/simplex.hpp"
#include "mathematics/simplex_value.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<long double> available(n), price(m);
    cp::RealMatrix recipe(n, std::vector<long double>(m));
    for (auto& x : available) std::cin >> x;
    for (int j = 0; j < m; ++j) {
        for (int i = 0; i < n; ++i) {
            std::cin >> recipe[i][j];
            recipe[i][j] /= 100;
        }
        std::cin >> price[j];
    }
    cp::RealVector x;
    const auto value = cp::simplex_value(recipe, available, price, x);
    if (!std::isfinite(value)) return 1;
    std::cout << std::fixed << std::setprecision(2) << value << '\n';
}
