// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

#include "interactive/protocol_algorithms.hpp"

void test_interactive_channel() {
    std::istringstream input("YES\n20\n");
    std::ostringstream output;
    cp::InteractiveChannel channel(input, output);
    assert(channel.ask<std::string>('?', 3) == "YES");
    assert(channel.ask<int>('S', 2) == 20);
    channel.report_permutation({3, 1, 2});
    assert(output.str() == "? 3\nS 2\n! 3 1 2\n");
}

void test_hidden_searches() {
    for (int target : {1, 333'333'333, 1'000'000'000}) {
        int queries = 0;
        const int found = cp::find_hidden_integer(1'000'000'000, [&](int probe) {
            ++queries;
            assert(probe >= 1 && probe <= 1'000'000'000);
            return probe < target;
        });
        assert(found == target && queries <= 30);
    }
    std::vector<int> permutation(1000);
    std::iota(permutation.rbegin(), permutation.rend(), 1);
    int comparisons = 0;
    const auto ranked = cp::find_ranked_permutation(1000, [&](int a, int b) {
        ++comparisons;
        return permutation[a - 1] < permutation[b - 1];
    });
    assert(ranked == permutation && comparisons <= 10000);
    int bit_queries = 0;
    const auto recovered = cp::find_binary_permutation(1000, [&](const auto& bits) {
        ++bit_queries;
        std::string response;
        for (int a : permutation) response.push_back(bits[a - 1]);
        return response;
    });
    assert(recovered == permutation && bit_queries == 10);
}

void test_scores_and_chairs() {
    const std::vector<int> first{11, 9, 4, 2}, second{12, 10, 8, 1};
    const std::vector<int> merged{12, 11, 10, 9, 8, 4, 2, 1};
    for (int k = 1; k <= 8; ++k) {
        int queries = 0;
        const auto score = cp::kth_highest_two_score_lists(4, k, [&](char country, int rank) {
            ++queries;
            assert(1 <= rank && rank <= 4);
            return (country == 'F' ? first : second)[rank - 1];
        });
        assert(score == merged[k - 1] && queries <= 100);
    }
    for (const auto& color : {std::string("RBRBR"), std::string("RBBRB"), std::string(19, 'R')}) {
        int queries = 0;
        const auto n = static_cast<int>(color.size());
        const auto pair = cp::find_matching_chairs(n, [&](int chair) {
            ++queries;
            assert(1 <= chair && chair <= n);
            return color[chair - 1];
        });
        assert(color[pair - 1] == color[pair % n] && queries <= 20);
    }
}

void test_inversion_feedback() {
    for (int n = 1; n <= 7; ++n) {
        std::vector<int> permutation(n);
        std::iota(permutation.begin(), permutation.end(), 1);
        do {
            auto hidden = permutation;
            int queries = 0;
            bool complete = false;
            cp::sort_with_inversion_feedback(n, [&](int left, int right) {
                assert(!complete && 1 <= left && left <= right && right <= n);
                ++queries;
                std::reverse(hidden.begin() + left - 1, hidden.begin() + right);
                std::int64_t count = 0;
                for (int i = 0; i < n; ++i) {
                    for (int j = i + 1; j < n; ++j) count += hidden[i] > hidden[j];
                }
                complete = count == 0;
                return count;
            });
            assert(complete && queries <= 4 * n);
        } while (std::next_permutation(permutation.begin(), permutation.end()));
    }
}

int main() {
    test_interactive_channel();
    test_hidden_searches();
    test_scores_and_chairs();
    test_inversion_feedback();
}
