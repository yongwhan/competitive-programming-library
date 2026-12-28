// SPDX-License-Identifier: MIT
#ifndef CP_SORTING_SEARCHING_SCHEDULING_HPP
#define CP_SORTING_SEARCHING_SCHEDULING_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <limits>
#include <numeric>
#include <queue>
#include <set>
#include <utility>
#include <vector>

namespace cp {

using TimeInterval = std::pair<std::int64_t, std::int64_t>;

// Peak occupancy on nonempty half-open intervals [arrival, departure).
inline int maximum_half_open_overlap(const std::vector<TimeInterval>& intervals) {
    std::vector<std::pair<std::int64_t, int>> events;
    events.reserve(2 * intervals.size());
    for (const auto& [arrival, departure] : intervals) {
        events.emplace_back(arrival, 1);
        events.emplace_back(departure, -1);
    }
    std::sort(events.begin(), events.end());
    int active = 0, maximum = 0;
    for (const auto& event : events) {
        active += event.second;
        maximum = std::max(maximum, active);
    }
    return maximum;
}

// Maximum number of nonempty half-open jobs completed by interchangeable workers.
inline std::size_t maximum_half_open_schedule(std::vector<TimeInterval> jobs, std::size_t workers) {
    std::sort(jobs.begin(), jobs.end(), [](const auto& a, const auto& b) {
        return a.second < b.second;
    });
    workers = std::min(workers, jobs.size());
    std::multiset<std::int64_t> available;
    for (std::size_t i = 0; i < workers; ++i) available.insert(std::numeric_limits<std::int64_t>::min());
    std::size_t count = 0;
    for (const auto& [begin, end] : jobs) {
        auto after = available.upper_bound(begin);
        if (after == available.begin()) continue;
        available.erase(std::prev(after));
        available.insert(end);
        ++count;
    }
    return count;
}

struct ClosedIntervalAssignment {
    std::size_t room_count;
    std::vector<std::size_t> rooms;
};

// Assign one-based room IDs to closed intervals in the original input order.
inline ClosedIntervalAssignment assign_closed_intervals(const std::vector<TimeInterval>& intervals) {
    std::vector<std::size_t> order(intervals.size());
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
        if (intervals[a] != intervals[b]) return intervals[a] < intervals[b];
        return a < b;
    });

    using Entry = std::pair<std::int64_t, std::size_t>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> occupied;
    ClosedIntervalAssignment result{0, std::vector<std::size_t>(intervals.size())};
    for (auto index : order) {
        const auto [begin, end] = intervals[index];
        std::size_t room;
        if (!occupied.empty() && occupied.top().first < begin) {
            room = occupied.top().second;
            occupied.pop();
        } else {
            room = ++result.room_count;
        }
        occupied.emplace(end, room);
        result.rooms[index] = room;
    }
    return result;
}

// All tasks start available. Reward is deadline minus completion time.
inline std::int64_t maximum_deadline_reward(std::vector<TimeInterval> tasks) {
    std::sort(tasks.begin(), tasks.end());
    std::int64_t time = 0, reward = 0;
    for (const auto& [duration, deadline] : tasks) {
        time += duration;
        reward += deadline - time;
    }
    return reward;
}

// Both readers must read all books, and one reader at a time may use a book.
inline std::int64_t two_reader_finish_time(const std::vector<std::int64_t>& durations) {
    if (durations.empty()) return 0;
    const auto largest = *std::max_element(durations.begin(), durations.end());
    return std::max(2 * largest, std::accumulate(durations.begin(), durations.end(), std::int64_t{0}));
}

}  // namespace cp
#endif
