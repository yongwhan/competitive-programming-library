// SPDX-License-Identifier: MIT
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "strings/palindromic_tree.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string text;
    if (!(std::cin >> text)) {
        return 0;
    }
    cp::PalindromicTree tree;
    std::vector<std::size_t> suffixes;
    suffixes.reserve(text.size());
    for (char letter : text) {
        tree.append(letter);
        suffixes.push_back(tree.longest_suffix_id());
    }

    std::cout << tree.distinct_count() << '\n';
    for (std::size_t id = 1; id <= tree.distinct_count(); ++id) {
        const auto links = tree.links(id);
        std::cout << links.parent << ' ' << links.suffix << '\n';
    }
    for (std::size_t i = 0; i < suffixes.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << suffixes[i];
    }
    std::cout << '\n';
}
