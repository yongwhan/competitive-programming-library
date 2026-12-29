#include "first_of_her_name.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> parent(n + 1);
    std::string letters(n + 1, ' ');
    for (int i = 1; i <= n; ++i)
        std::cin >> letters[i] >> parent[i];

    cplib::SuffixCounts ac(1'000'001);
    std::vector<int> terminals;
    terminals.reserve(q);
    std::string query;
    for (int j = 0; j < q; ++j) {
        std::cin >> query;
        std::reverse(query.begin(), query.end());
        terminals.push_back(ac.insert(query));
    }
    ac.build();
    cplib::name_prefix_counts(ac, parent, letters, terminals);
    for (int answer : terminals) std::cout << answer << '\n';
}
