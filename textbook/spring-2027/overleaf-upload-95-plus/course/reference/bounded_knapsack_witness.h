#pragma once
#include <algorithm>
#include <deque>
#include <optional>
#include <vector>

namespace course_ref {

struct BoundedItem {
    int weight;
    long long value;
    int copies;
};

using ExactWeights = std::vector<std::optional<long long>>;

// Entries are optimal values for exact weights. The input is nonempty,
// weight and copies are nonnegative, and every reachable optimum fits
// in signed 64 bits. Report -1 copies only for unreachable weights.
template<class Record>
ExactWeights bounded_item_choices(const ExactWeights& old, BoundedItem item,
                                  Record record) {
    using Wide = __int128;
    int capacity = static_cast<int>(old.size()) - 1;
    ExactWeights next(old.size());
    if (item.weight == 0) {
        int take = item.value > 0 ? item.copies : 0;
        for (int x = 0; x <= capacity; ++x) {
            if (old[x]) next[x] = static_cast<long long>(*old[x] + Wide(take) * item.value);
            record(x, old[x] ? take : -1);
        }
        return next;
    }

    struct Candidate {
        int position;
        Wide key;
    };
    for (int r = 0; r < item.weight && r <= capacity; ++r) {
        std::deque<Candidate> window;
        for (int t = 0; t <= (capacity - r) / item.weight; ++t) {
            int x = r + t * item.weight;
            while (!window.empty() && window.front().position < t - item.copies)
                window.pop_front();
            Wide offset = Wide(t) * item.value;
            if (old[x]) {
                Wide key = *old[x] - offset;
                while (!window.empty() && window.back().key <= key)
                    window.pop_back();
                window.push_back({t, key});
            }
            int take = -1;
            if (!window.empty()) {
                next[x] = static_cast<long long>(offset + window.front().key);
                take = t - window.front().position;
            }
            record(x, take);
        }
    }
    return next;
}

// Recover an optimum of exact weight target. Among value ties, minimize
// the copy vector read from last item to first.
inline std::optional<std::vector<int>> bounded_knapsack_choices(
    const std::vector<BoundedItem>& items, int target
) {
    ExactWeights values(target + 1);
    values[0] = 0;
    std::vector<std::vector<int>> used;
    used.reserve(items.size());
    for (const auto& item : items) {
        auto& row = used.emplace_back(target + 1);
        values = bounded_item_choices(values, item, [&](int x, int take) {
            row[x] = take;
        });
    }
    if (!values[target]) return std::nullopt;
    std::vector<int> answer(items.size());
    for (std::size_t i = items.size(); i > 0; --i) {
        int take = used[i - 1][target];
        answer[i - 1] = take;
        target -= take * items[i - 1].weight;
    }
    return answer;
}

}  // namespace course_ref
