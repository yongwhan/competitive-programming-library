// SPDX-License-Identifier: MIT
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <string_view>
#include <vector>

#include "strings/suffix_array.hpp"

namespace {

bool measure(std::string_view label, const std::string& text) {
    using Clock = std::chrono::steady_clock;
    const auto start = Clock::now();
    const auto order = cp::suffix_array(text);
    const auto built = Clock::now();
    const auto lcp = cp::longest_common_prefixes(text, order);
    const std::chrono::duration<double, std::milli> build = built - start;
    const std::chrono::duration<double, std::milli> lcp_time = Clock::now() - built;
    const auto checksum = std::accumulate(lcp.begin(), lcp.end(), std::uint64_t{0});
    std::cout << label << ", " << text.size() << " bytes, checksum " << checksum
              << ", suffix array " << build.count() << " ms, LCP " << lcp_time.count() << " ms\n";

    // Validate the permutation and order in linear time. If the first bytes tie,
    // the suffix order must agree with the order of the tails (empty sorts first).
    const auto size = text.size();
    if (order.size() != size || lcp.size() != size - 1) {
        return false;
    }
    std::vector<std::size_t> rank(size + 1, 0);
    for (std::size_t i = 0; i < size; ++i) {
        if (order[i] >= size || rank[order[i]] != 0) {
            return false;
        }
        rank[order[i]] = i + 1;
    }
    for (std::size_t i = 1; i < size; ++i) {
        const auto a = order[i - 1];
        const auto b = order[i];
        const auto first = static_cast<unsigned char>(text[a]);
        const auto second = static_cast<unsigned char>(text[b]);
        if (first > second || (first == second && rank[a + 1] >= rank[b + 1])) {
            return false;
        }
    }
    if (label == "equal") {
        for (std::size_t i = 0; i < lcp.size(); ++i) {
            if (lcp[i] != i + 1) {
                return false;
            }
        }
    }
    return true;
}

}  // namespace

int main() {
    constexpr std::size_t count = 250'000;
    const std::string equal(count, 'a');
    std::string periodic(count, 'a'), binary(count, 'a'), bytes(count, 'a');
    std::mt19937 random(17);
    for (std::size_t i = 0; i < count; ++i) {
        periodic[i] = "abracadabra"[i % 11];
        binary[i] = static_cast<char>('a' + random() % 2);
        bytes[i] = static_cast<char>(random() % 256);
    }
    return !(measure("equal", equal) && measure("periodic", periodic)
             && measure("random binary", binary) && measure("random bytes", bytes));
}
