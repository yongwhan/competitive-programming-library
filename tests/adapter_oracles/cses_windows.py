# SPDX-License-Identifier: MIT
"""Direct per-window models for the CSES Sliding Window Problems."""

from collections import Counter
from functools import reduce
from itertools import combinations
from operator import or_, xor

from .common import lines


def windows(values, k):
    return (values[i:i + k] for i in range(len(values) - k + 1))


def generated_values(n, seed, a, b, c):
    values = [seed]
    for _ in range(1, n):
        values.append((values[-1] * a + b) % c)
    return values


def generated_case(rng, case, model):
    n = rng.randint(1, 65)
    k = [1, n, rng.randint(1, n)][case % 3]
    if case % 4 == 0:
        params = (rng.randint(0, 10**9), 10**9, 10**9, rng.choice([1, 999999937, 10**9]))
    else:
        params = tuple(rng.randint(0, 40) for _ in range(3)) + (rng.randint(1, 65),)
    values = generated_values(n, *params)
    return lines((n, k), params), [reduce(xor, map(model, windows(values, k)), 0)]


def sliding_window_sum(rng, case):
    return generated_case(rng, case, sum)


def sliding_window_minimum(rng, case):
    return generated_case(rng, case, min)


def sliding_window_xor(rng, case):
    return generated_case(rng, case, lambda window: reduce(xor, window, 0))


def sliding_window_or(rng, case):
    return generated_case(rng, case, lambda window: reduce(or_, window, 0))


def array_case(rng, case, model, *, mex=False, heights=False):
    n = rng.randint(1, 22 if heights else 35)
    k = [1, n, rng.randint(1, n)][case % 3]
    low = int(not mex)
    values = rng.choices(range(low, 12), k=n)
    if case % 5 == 0:
        values = rng.choices((low, 10**9 - 1, 10**9), k=n)
    return lines((n, k), values), [model(window) for window in windows(values, k)]


def sliding_window_distinct_values(rng, case):
    return array_case(rng, case, lambda window: len(set(window)))


def sliding_window_mode(rng, case):
    def mode(window):
        frequencies = Counter(window)
        highest = max(frequencies.values())
        return min(value for value, count in frequencies.items() if count == highest)

    return array_case(rng, case, mode)


def sliding_window_mex(rng, case):
    def mex(window):
        present = set(window)
        return next(i for i in range(len(window) + 1) if i not in present)

    return array_case(rng, case, mex, mex=True)


def sliding_window_median(rng, case):
    return array_case(rng, case, lambda window: sorted(window)[(len(window) - 1) // 2])


def sliding_window_cost(rng, case):
    def minimum_cost(window):
        return min(sum(abs(value - target) for value in window) for target in set(window))

    return array_case(rng, case, minimum_cost)


def sliding_window_inversions(rng, case):
    return array_case(rng, case, lambda window: sum(a > b for a, b in combinations(window, 2)))


def rectangle_area(window):
    return max(min(window[l:r]) * (r - l) for l, r in combinations(range(len(window) + 1), 2))


def sliding_window_advertisement(rng, case):
    return array_case(rng, case, rectangle_area, heights=True)
