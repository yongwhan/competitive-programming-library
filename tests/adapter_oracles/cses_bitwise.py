# SPDX-License-Identifier: MIT
"""Direct bit, subset, subarray and XOR-pyramid models for small cases."""

from functools import reduce
from itertools import combinations
from operator import and_, xor

from .common import MOD, lines


def subset_xors(values):
    return sorted(reduce(xor, subset, 0) for size in range(len(values) + 1)
                  for subset in combinations(values, size))


def subarray_xors(values):
    results = set()
    for first in range(len(values)):
        value = 0
        for x in values[first:]:
            value ^= x
            results.add(value)
    return sorted(results)


def counting_bits(rng, case):
    n = rng.randint(1, 3500)
    return lines(n), [sum(bin(value).count("1") for value in range(1, n + 1))]


def maximum_xor_subarray(rng, case):
    n = rng.randint(1, 32)
    pool = (0, 1, 2, 3, 1 << 29, 10**9) if case % 3 == 0 else range(48)
    values = rng.choices(pool, k=n)
    return lines(n, values), [max(subarray_xors(values))]


def maximum_xor_subset(rng, case):
    n = rng.randint(1, 11)
    pool = (0, 4, 9, 1 << 29, 10**9) if case % 3 == 0 else range(50)
    values = rng.choices(pool, k=n)
    return lines(n, values), [max(subset_xors(values))]


def number_of_subset_xors(rng, case):
    n = rng.randint(1, 11)
    values = rng.choices(range(8 if case % 3 == 0 else 57), k=n)
    return lines(n, values), [len(set(subset_xors(values)))]


def k_subset_xors(rng, case):
    n = rng.randint(1, 12)
    pool = (0, 3, 5, 6, 1 << 29) if case % 3 == 0 else range(125)
    values = rng.choices(pool, k=n)
    k = rng.choice([1, 1 << n, rng.randint(1, 1 << n)])
    return lines((n, k), values), subset_xors(values)[:k]


def all_subarray_xors(rng, case):
    n = rng.randint(1, 30)
    values = rng.choices((0, 1, 255, 256, 1023) if case % 3 == 0 else range(100), k=n)
    xors = subarray_xors(values)
    return lines(n, values), [len(xors), *xors]


def pyramid(values):
    result = [values]
    while len(result[-1]) > 1:
        row = result[-1]
        result.append([a ^ b for a, b in zip(row, row[1:])])
    return result


def pyramid_input(rng, case):
    n = rng.randint(1, 45)
    return rng.choices([1, 2, 3, 1 << 29, 10**9] if case % 3 == 0 else range(1, 100), k=n)


def xor_pyramid_peak(rng, case):
    values = pyramid_input(rng, case)
    return lines(len(values), values), pyramid(values)[-1]


def xor_pyramid_diagonal(rng, case):
    values = pyramid_input(rng, case)
    return lines(len(values), values), [row[0] for row in pyramid(values)]


def xor_pyramid_row(rng, case):
    values = pyramid_input(rng, case)
    n = len(values)
    row = [1, n, rng.randint(1, n)][case % 3]
    return lines((n, row), values), pyramid(values)[n - row]


def sos_bit_problem(rng, case):
    values = rng.choices(range(1, 75 if case % 3 == 0 else 300), k=rng.randint(1, 32))
    result = []
    for x in values:
        result.extend((sum(x | y == x for y in values), sum(x & y == x for y in values),
                       sum(x & y != 0 for y in values)))
    return lines(len(values), values), result


def and_subset_count(rng, case):
    n = rng.randint(1, 13)
    values = rng.choices(range(0, n + 1), k=n)
    counts = [0] * (n + 1)
    for size in range(1, n + 1):
        for subset in combinations(values, size):
            counts[reduce(and_, subset)] += 1
    return lines(n, values), [value % MOD for value in counts]
