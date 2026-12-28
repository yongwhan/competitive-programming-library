# SPDX-License-Identifier: MIT
"""Brute-force and witness checks for CSES Sorting and Searching."""

from collections import deque
from functools import lru_cache
from itertools import combinations, permutations, product

from .common import MOD, lines


def values(rng, *, length=18, low=1, high=15):
    return [rng.randint(low, high) for _ in range(rng.randint(1, length))]


def subarrays(array):
    for left in range(len(array)):
        for right in range(left + 1, len(array) + 1):
            yield array[left:right]


def distinct_numbers(rng, case):
    array = values(rng)
    return lines(len(array), array), [len(set(array))]


def apartments(rng, case):
    desired, available = values(rng, length=7), values(rng, length=7)
    tolerance = rng.randint(0, 6)

    @lru_cache(maxsize=None)
    def match(i, used):
        if i == len(desired):
            return 0
        best = match(i + 1, used)
        for j, size in enumerate(available):
            if not (used & (1 << j)) and abs(desired[i] - size) <= tolerance:
                best = max(best, 1 + match(i + 1, used | (1 << j)))
        return best

    return lines((len(desired), len(available), tolerance), desired, available), [match(0, 0)]


def ferris_wheel(rng, case):
    capacity = rng.randint(2, 15)
    weights = tuple(values(rng, length=10, high=capacity))

    @lru_cache(maxsize=None)
    def pack(remaining):
        if not remaining:
            return 0
        smallest_case = pack(remaining[1:])
        for j in range(1, len(remaining)):
            if remaining[0] + remaining[j] <= capacity:
                smallest_case = min(smallest_case, pack(remaining[1:j] + remaining[j + 1:]))
        return 1 + smallest_case

    return lines((len(weights), capacity), weights), [pack(weights)]


def concert_tickets(rng, case):
    tickets, offers = values(rng), values(rng)
    remaining = tickets.copy()
    result = []
    for budget in offers:
        price = max((price for price in remaining if price <= budget), default=-1)
        result.append(price)
        if price != -1:
            remaining.remove(price)
    return lines((len(tickets), len(offers)), tickets, offers), result


def restaurant_customers(rng, case):
    times = rng.sample(range(1, 100), 2 * rng.randint(1, 12))
    stays = [tuple(sorted(pair)) for pair in zip(times[::2], times[1::2])]
    answer = max(sum(a <= time < b for a, b in stays) for time in times)
    return lines(len(stays), *stays), [answer]


def movie_model(movies, workers):
    ordered = sorted(movies)
    best = 0
    for size in range(1, len(ordered) + 1):
        for selected in combinations(ordered, size):
            if all(sum(a <= time < b for a, b in selected) <= workers for time, _ in selected):
                best = size
                break
    return best


def movie_festival(rng, case):
    movies = [(start, start + rng.randint(1, 5)) for start in values(rng, length=10)]
    return lines(len(movies), *movies), [movie_model(movies, 1)]


def witness_sum_validator(array, target, count):
    exists = any(sum(group) == target for group in combinations(array, count))

    def check(output):
        fields = output.split()
        if not exists:
            assert fields == ["IMPOSSIBLE"], "no such set of indices"
            return
        indices = list(map(int, fields))
        assert len(indices) == count and len(set(indices)) == count, "need distinct indices"
        assert all(1 <= i <= len(array) for i in indices), "index outside array"
        assert sum(array[i - 1] for i in indices) == target, "indices do not sum to target"

    return check


def sum_of_values(rng, count):
    array = values(rng, length=13)
    target = rng.randint(1, count * 15 + 2)
    if len(array) >= count and rng.choice([False, True]):
        target = sum(rng.sample(array, count))
    return lines((len(array), target), array), witness_sum_validator(array, target, count)


def sum_of_two_values(rng, case):
    return sum_of_values(rng, 2)


def sum_of_three_values(rng, case):
    return sum_of_values(rng, 3)


def sum_of_four_values(rng, case):
    return sum_of_values(rng, 4)


def maximum_subarray_sum(rng, case):
    array = values(rng, low=-15, high=10)
    return lines(len(array), array), [max(map(sum, subarrays(array)))]


def stick_lengths(rng, case):
    array = values(rng)
    answer = min(sum(abs(length - size) for length in array) for size in range(min(array), max(array) + 1))
    return lines(len(array), array), [answer]


def missing_coin_sum(rng, case):
    array = values(rng, length=12, high=10)
    possible = {sum(subset) for size in range(len(array) + 1) for subset in combinations(array, size)}
    return lines(len(array), array), [next(amount for amount in range(1, sum(array) + 2) if amount not in possible)]


def collection_rounds(array):
    needed = 1
    passes = 0
    while needed <= len(array):
        for value in array:
            if value == needed:
                needed += 1
        passes += 1
    return passes


def collecting_numbers(rng, case):
    n = rng.randint(1, 21)
    array = rng.sample(range(1, n + 1), n)
    return lines(n, array), [collection_rounds(array)]


def collecting_numbers_ii(rng, case):
    n = rng.randint(1, 21)
    array = rng.sample(range(1, n + 1), n)
    original = array.copy()
    queries = [(rng.randrange(n), rng.randrange(n)) for _ in range(rng.randint(1, 25))]
    answers = []
    for a, b in queries:
        array[a], array[b] = array[b], array[a]
        answers.append(collection_rounds(array))
    return lines((n, len(queries)), original, *((a + 1, b + 1) for a, b in queries)), answers


def playlist(rng, case):
    array = values(rng)
    return lines(len(array), array), [max(len(part) for part in subarrays(array) if len(part) == len(set(part)))]


def distinct_values_subarrays(rng, case):
    array = values(rng)
    return lines(len(array), array), [sum(len(part) == len(set(part)) for part in subarrays(array))]


def distinct_values_subsequences(rng, case):
    array = values(rng, length=12, high=8)
    total = sum(len(set(seq)) == len(seq) for size in range(1, len(array) + 1)
                for seq in combinations(array, size))
    return lines(len(array), array), [total % MOD]


def towers(rng, case):
    array = values(rng, length=9, high=9)

    @lru_cache(maxsize=None)
    def stack(i, tops):
        if i == len(array):
            return len(tops)
        value = array[i]
        best = stack(i + 1, tuple(sorted((*tops, value))))
        for j, top in enumerate(tops):
            if value < top:
                best = min(best, stack(i + 1, tuple(sorted((*tops[:j], value, *tops[j + 1:])))))
        return best

    return lines(len(array), array), [stack(0, ())]


def traffic_lights(rng, case):
    length = rng.randint(2, 55)
    positions = rng.sample(range(1, length), rng.randint(1, min(18, length - 1)))
    road = [0] + [1] * (length - 1) + [0]
    answers = []
    for position in positions:
        road[position] = 0
        longest = current = 0
        for point in road:
            current = current + 1 if point else 0
            longest = max(longest, current)
        answers.append(longest + 1)
    return lines((length, len(positions)), positions), answers


def elimination(n, skipped):
    circle = deque(range(1, n + 1))
    order = []
    while circle:
        circle.rotate(-(skipped % len(circle)))
        order.append(circle.popleft())
    return order


def josephus_problem_i(rng, case):
    n = rng.randint(1, 55)
    return lines(n), elimination(n, 1)


def josephus_problem_ii(rng, case):
    n = rng.randint(1, 55)
    skipped = rng.choice([0, 1, rng.randint(2, 150), 10 ** 9])
    return lines((n, skipped)), elimination(n, skipped)


def nested_model(rng, as_counts):
    intervals = rng.sample(list(combinations(range(1, 17), 2)), rng.randint(1, 21))
    contains = [0] * len(intervals)
    contained = [0] * len(intervals)
    for i, (a, b) in enumerate(intervals):
        for j, (c, d) in enumerate(intervals):
            if i != j and a <= c and d <= b:
                contains[i] += 1
                contained[j] += 1
    result = contains + contained
    return lines(len(intervals), *intervals), result if as_counts else [int(x > 0) for x in result]


def nested_ranges_check(rng, case):
    return nested_model(rng, False)


def nested_ranges_count(rng, case):
    return nested_model(rng, True)


def room_validator(intervals):
    minimum = max(sum(a <= time <= b for a, b in intervals) for time, _ in intervals)

    def check(output):
        result = list(map(int, output.split()))
        assert result and result[0] == minimum, "room count is not optimal"
        assignments = result[1:]
        assert len(assignments) == len(intervals), "need one room per customer"
        assert all(1 <= room <= minimum for room in assignments), "room number outside range"
        for i, j in combinations(range(len(intervals)), 2):
            a, b = intervals[i]
            c, d = intervals[j]
            assert assignments[i] != assignments[j] or b < c or d < a, "room has overlapping reservations"

    return check


def room_allocation(rng, case):
    intervals = [(start, start + rng.randint(0, 7)) for start in values(rng)]
    return lines(len(intervals), *intervals), room_validator(intervals)


def factory_machines(rng, case):
    periods = values(rng)
    pieces = rng.randint(1, 50)
    time, produced = 0, 0
    while produced < pieces:
        time += 1
        produced += sum(time % period == 0 for period in periods)
    return lines((len(periods), pieces), periods), [time]


def tasks_and_deadlines(rng, case):
    tasks = [(rng.randint(1, 12), rng.randint(1, 25)) for _ in range(rng.randint(1, 7))]

    def reward(sequence):
        time = score = 0
        for duration, deadline in sequence:
            time += duration
            score += deadline - time
        return score

    return lines(len(tasks), *tasks), [max(map(reward, permutations(tasks)))]


def two_readers_model(durations):
    n = len(durations)
    # For each pair of reader orders and each per-book precedence, simulate
    # the earliest possible schedule as a topological walk over all reads.
    orders = list(permutations(range(n)))
    best = 2 * sum(durations)
    lower_bound = max(sum(durations), 2 * max(durations))
    for a_order in orders:
        for b_order in orders:
            for first_reader in product((0, 1), repeat=n):
                edges = [[] for _ in range(2 * n)]
                incoming = [0] * (2 * n)

                def edge(a, b):
                    edges[a].append(b)
                    incoming[b] += 1

                for reader, order in enumerate((a_order, b_order)):
                    for a, b in zip(order, order[1:]):
                        edge(reader * n + a, reader * n + b)
                for book, reader in enumerate(first_reader):
                    edge(reader * n + book, (1 - reader) * n + book)
                queue = [read for read, degree in enumerate(incoming) if degree == 0]
                start = [0] * (2 * n)
                end = 0
                for read in queue:
                    finish = start[read] + durations[read % n]
                    end = max(end, finish)
                    for after in edges[read]:
                        start[after] = max(start[after], finish)
                        incoming[after] -= 1
                        if incoming[after] == 0:
                            queue.append(after)
                if len(queue) == 2 * n:
                    best = min(best, end)
                    if best == lower_bound:
                        return best
    return best


def reading_books(rng, case):
    durations = values(rng, length=4)
    return lines(len(durations), durations), [two_readers_model(durations)]


def nearest_smaller_values(rng, case):
    array = values(rng)
    result = [next((i + 1 for i in range(j - 1, -1, -1) if array[i] < value), 0)
              for j, value in enumerate(array)]
    return lines(len(array), array), result


def subarray_sums_i(rng, case):
    array = values(rng)
    target = rng.randint(1, 45)
    return lines((len(array), target), array), [sum(sum(part) == target for part in subarrays(array))]


def subarray_sums_ii(rng, case):
    array = values(rng, low=-6, high=6)
    target = rng.randint(-30, 30)
    return lines((len(array), target), array), [sum(sum(part) == target for part in subarrays(array))]


def subarray_divisibility(rng, case):
    array = values(rng, low=-15, high=10)
    n = len(array)
    return lines(n, array), [sum(sum(part) % n == 0 for part in subarrays(array))]


def distinct_values_subarrays_ii(rng, case):
    array = values(rng)
    limit = rng.randint(1, len(array))
    return lines((len(array), limit), array), [sum(len(set(part)) <= limit for part in subarrays(array))]


def array_division(rng, case):
    array = values(rng, length=11)
    n = len(array)
    parts = rng.randint(1, n)
    answer = min(max(sum(array[left:right]) for left, right in zip((0, *cuts), (*cuts, n)))
                 for cuts in combinations(range(1, n), parts - 1))
    return lines((n, parts), array), [answer]


def movie_festival_ii(rng, case):
    movies = [(start, start + rng.randint(1, 5)) for start in values(rng, length=10)]
    workers = rng.randint(1, len(movies))
    return lines((len(movies), workers), *movies), [movie_model(movies, workers)]


def maximum_subarray_sum_ii(rng, case):
    array = values(rng, low=-15, high=10)
    longest = rng.randint(1, len(array))
    shortest = rng.randint(1, longest)
    return lines((len(array), shortest, longest), array), [max(sum(part) for part in subarrays(array)
                                                              if shortest <= len(part) <= longest)]
