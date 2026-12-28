// SPDX-License-Identifier: MIT
#include <iostream>
#include <string>

#include "interactive/protocol_algorithms.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    cp::InteractiveChannel judge(std::cin, std::cout);
    const auto answer = cp::find_hidden_integer(1'000'000'000, [&](int probe) {
        return judge.ask<std::string>('?', probe) == "YES";
    });
    judge.send('!', answer);
}
