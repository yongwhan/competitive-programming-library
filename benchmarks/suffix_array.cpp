// SPDX-License-Identifier: MIT
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <string>

#include "strings/suffix_array.hpp"

int main() {
    constexpr std::size_t count = 250'000;
    const std::string text(count, 'a');
    using Clock = std::chrono::steady_clock;
    const auto start = Clock::now();
    const auto order = cp::suffix_array(text);
    const auto built = Clock::now();
    const auto lcp = cp::longest_common_prefixes(text, order);
    const std::chrono::duration<double, std::milli> lcp_time = Clock::now() - built;
    const std::chrono::duration<double, std::milli> build = built - start;
    const auto checksum = std::accumulate(lcp.begin(), lcp.end(), std::uint64_t{0});
    std::cout << count << " equal bytes, checksum " << checksum
              << ", suffix array " << build.count() << " ms, LCP " << lcp_time.count() << " ms\n";
    for (std::size_t i = 0; i < count; ++i) {
        if (order[i] != count - i - 1 || (i + 1 < count && lcp[i] != i + 1)) {
            return 1;
        }
    }
}
