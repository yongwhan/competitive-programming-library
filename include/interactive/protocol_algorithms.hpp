// SPDX-License-Identifier: MIT
#ifndef CP_INTERACTIVE_PROTOCOL_ALGORITHMS_HPP
#define CP_INTERACTIVE_PROTOCOL_ALGORITHMS_HPP

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <istream>
#include <numeric>
#include <ostream>
#include <string>
#include <vector>

namespace cp {

// A flushed, line-oriented channel. The judge closing its input ends the session.
class InteractiveChannel {
public:
    InteractiveChannel(std::istream& input, std::ostream& output) : input_(input), output_(output) {}

    template<class First, class... Rest>
    void send(const First& first, const Rest&... rest) {
        output_ << first;
        ((output_ << ' ' << rest), ...);
        output_ << std::endl;
    }

    template<class Reply, class... Fields>
    Reply ask(const Fields&... fields) {
        send(fields...);
        Reply reply{};
        if (!(input_ >> reply)) std::exit(EXIT_SUCCESS);
        return reply;
    }

    void report_permutation(const std::vector<int>& values) {
        output_ << '!';
        for (int value : values) output_ << ' ' << value;
        output_ << std::endl;
    }

private:
    std::istream& input_;
    std::ostream& output_;
};

// less_than_hidden(probe) reports whether probe is strictly below the answer.
template<class Compare>
int find_hidden_integer(int upper, Compare less_than_hidden) {
    int low = 1;
    while (low < upper) {
        const int middle = low + (upper - low) / 2;
        if (less_than_hidden(middle)) low = middle + 1;
        else upper = middle;
    }
    return low;
}

// Compare values by one-based position and return the value at each position.
template<class Less>
std::vector<int> find_ranked_permutation(int n, Less less) {
    std::vector<int> order(n), merged(n);
    std::iota(order.begin(), order.end(), 1);
    for (std::size_t width = 1; width < order.size(); width *= 2) {
        for (std::size_t left = 0; left < order.size(); left += 2 * width) {
            const auto middle = std::min(left + width, order.size());
            const auto right = std::min(left + 2 * width, order.size());
            std::merge(order.begin() + left, order.begin() + middle, order.begin() + middle,
                       order.begin() + right, merged.begin() + left, less);
        }
        order.swap(merged);
    }
    std::vector<int> result(n);
    for (int rank = 1; rank <= n; ++rank) result[order[rank - 1] - 1] = rank;
    return result;
}

// score(country, i) returns the one-based i-th highest score for F or S.
template<class Score>
int kth_highest_two_score_lists(int n, int k, Score score) {
    int low = std::max(0, k - n), high = std::min(k, n);
    while (low < high) {
        const int from_first = low + (high - low + 1) / 2;
        const int from_second = k - from_first;
        const auto first = score('F', from_first);
        const auto next_second = score('S', from_second + 1);
        if (first > next_second) low = from_first;
        else high = from_first - 1;
    }
    if (low == 0) return score('S', k);
    if (low == k) return score('F', k);
    const auto first_tail = score('F', low);
    return std::min(first_tail, score('S', k - low));
}

// scramble(bits) returns bits in the fixed hidden permutation's order.
template<class Scramble>
std::vector<int> find_binary_permutation(int n, Scramble scramble) {
    std::vector<int> result(n, 1);
    std::string probe(n, '0');
    for (std::int64_t bit = 1; bit < n; bit *= 2) {
        for (int i = 0; i < n; ++i) probe[i] = (i & bit) ? '1' : '0';
        const auto reply = scramble(probe);
        for (int i = 0; i < n; ++i) {
            if (reply[i] == '1') result[i] += static_cast<int>(bit);
        }
    }
    return result;
}

// Return the first chair of a matching adjacent pair on an odd two-color cycle.
template<class Color>
int find_matching_chairs(int n, Color color) {
    int left = 1;
    std::int64_t right = std::int64_t{n} + 1;
    const bool left_key = color(1) == 'B';
    // Chair n+1 is chair 1, but their index parities differ.
    while (right - left > 1) {
        const auto middle = static_cast<int>(left + (right - left) / 2);
        const bool key = (color(middle) == 'R') != (middle % 2 != 0);
        if (key == left_key) left = middle;
        else right = middle;
    }
    return left;
}

// Reverse a one-based inclusive range and return the new total inversion count.
// Stop querying immediately after the judge reports zero.
template<class Reverse>
void sort_with_inversion_feedback(int n, Reverse reverse_and_count) {
    const auto initial = reverse_and_count(1, 1);
    if (initial == 0) return;

    std::vector<std::int64_t> prefix(static_cast<std::size_t>(n) + 1);
    prefix[n] = initial;
    for (int end = 2; end < n; ++end) {
        const auto changed = reverse_and_count(1, end);
        if (changed == 0) return;
        const auto pairs = std::int64_t{end} * (end - 1) / 2;
        prefix[end] = (pairs + initial - changed) / 2;
        if (reverse_and_count(1, end) == 0) return;
    }

    std::vector<int> available(n), values(n);
    std::iota(available.begin(), available.end(), 1);
    for (int end = n; end > 0; --end) {
        const auto greater_before = prefix[end] - prefix[end - 1];
        const auto chosen = available.begin() + (end - 1 - greater_before);
        values[end - 1] = *chosen;
        available.erase(chosen);
    }
    for (int i = 0; i + 1 < n; ++i) {
        const auto found = std::find(values.begin() + i, values.end(), i + 1);
        if (found == values.begin() + i) continue;
        const auto end = static_cast<int>(found - values.begin()) + 1;
        if (reverse_and_count(i + 1, end) == 0) return;
        std::reverse(values.begin() + i, values.begin() + end);
    }
}

}  // namespace cp
#endif
