# SPDX-License-Identifier: MIT
"""Direct array, subset, and grid models for the CSES Range Queries adapters."""

from functools import reduce
from itertools import accumulate
from operator import xor

from .common import lines


def bounds(rng, length, step):
    if step % 7 == 0:
        return 0, length
    if step % 7 == 1:
        index = rng.randrange(length)
        return index, index + 1
    left = rng.randrange(length)
    return left, rng.randint(left + 1, length)


def sample_values(rng, index, *, signed=False):
    count = 1 if index == 0 else rng.randint(2, 14)
    magnitude = [rng.choice((1, 2, 10**9, rng.randint(1, 15))) for _ in range(count)]
    if signed:
        return [value * rng.choice((-1, 0, 1)) for value in magnitude]
    return magnitude


def max_subarray(values):
    return max([0] + [sum(values[i:j]) for i in range(len(values)) for j in range(i + 1, len(values) + 1)])


def visible_buildings(values):
    seen, tallest = 0, 0
    for height in values:
        if height > tallest:
            seen += 1
            tallest = height
    return seen


def static(rng, index, operation):
    values = sample_values(rng, index, signed=operation == "subarray")
    functions = {
        "sum": sum,
        "xor": lambda data: reduce(xor, data, 0),
        "visible": visible_buildings,
        "subarray": max_subarray,
        "distinct": lambda data: len(set(data)),
    }
    queries, expected = [], []
    for step in range(20):
        left, right = bounds(rng, len(values), step)
        queries.append((left + 1, right))
        expected.append(functions[operation](values[left:right]))
    return lines((len(values), len(queries)), values, *queries), expected


def point_updates(rng, index, operation):
    signed = operation in {"prefix", "subarray"}
    initial = sample_values(rng, index, signed=signed)
    values = initial.copy()
    queries, expected = [], []
    for step in range(36):
        if step % 3 != 0 or operation == "subarray":
            position = rng.randrange(len(values))
            value = rng.choice([1, 10**9, values[position], rng.randint(1, 20)])
            if signed and step % 4 == 0:
                value = -value
            values[position] = value
            if operation == "subarray":
                queries.append((position + 1, value))
                expected.append(max_subarray(values))
            else:
                queries.append((1, position + 1, value))
            continue
        if operation == "pizzeria":
            position = rng.randrange(len(values))
            queries.append((2, position + 1))
            expected.append(min(price + abs(position - i) for i, price in enumerate(values)))
            continue
        left, right = bounds(rng, len(values), step)
        queries.append((2, left + 1, right))
        data = values[left:right]
        if operation == "sum":
            expected.append(sum(data))
        elif operation == "minimum":
            expected.append(min(data))
        elif operation == "prefix":
            expected.append(max([0, *accumulate(data)]))
        else:
            expected.append("YES" if len(set(data)) == len(data) else "NO")
    return lines((len(values), len(queries)), initial, *queries), expected


def range_updates(rng, index, *, point_only):
    initial = sample_values(rng, index)
    if not point_only:
        initial = [min(value, 10**6) for value in initial]
    values = initial.copy()
    queries, expected = [], []
    for step in range(42):
        left, right = bounds(rng, len(values), step)
        choice = step % 5
        if choice in {0, 3}:
            if point_only:
                queries.append((2, left + 1))
                expected.append(values[left])
            else:
                queries.append((3, left + 1, right))
                expected.append(sum(values[left:right]))
        else:
            value = rng.choice((1, 10**9 if point_only else 10**6, rng.randint(1, 20)))
            if choice == 2 and not point_only:
                queries.append((2, left + 1, right, value))
                values[left:right] = [value] * (right - left)
            else:
                queries.append((1, left + 1, right, value))
                for i in range(left, right):
                    values[i] += value
    return lines((len(values), len(queries)), initial, *queries), expected


def forest(rng, index, *, dynamic):
    n = 1 if index == 0 else rng.randint(2, 9)
    grid = [[rng.randrange(2) for _ in range(n)] for _ in range(n)]
    initial = ["".join("*" if cell else "." for cell in row) for row in grid]
    queries, expected = [], []
    for step in range(24):
        if dynamic and step % 3 != 0:
            row, column = (0, n - 1) if step % 4 != 0 else (rng.randrange(n), rng.randrange(n))
            grid[row][column] ^= 1
            queries.append((1, row + 1, column + 1))
        else:
            top, bottom = bounds(rng, n, step)
            left, right = bounds(rng, n, step + 1)
            rectangle = (top + 1, left + 1, bottom, right)
            queries.append((2, *rectangle) if dynamic else rectangle)
            expected.append(sum(sum(row[left:right]) for row in grid[top:bottom]))
    return lines((n, len(queries)), *initial, *queries), expected


def hotels(rng, index):
    initial = sample_values(rng, index)
    rooms = initial.copy()
    requests = [rng.choice((1, 10**9, rng.randint(1, 20))) for _ in range(30)]
    expected = []
    for group in requests:
        choice = next((i for i, remaining in enumerate(rooms) if remaining >= group), None)
        expected.append(0 if choice is None else choice + 1)
        if choice is not None:
            rooms[choice] -= group
    return lines((len(rooms), len(requests)), initial, requests), expected


def salaries(rng, index):
    initial = sample_values(rng, index)
    pay = initial.copy()
    queries, expected = [], []
    for step in range(30):
        if step % 3 == 0:
            choice = rng.randrange(len(pay))
            value = rng.choice((1, 10**9, pay[0], rng.randint(1, 25)))
            pay[choice] = value
            queries.append(("!", choice + 1, value))
        else:
            a, b = sorted(rng.choices([1, 10**9, pay[-1], rng.randint(1, 24)], k=2))
            queries.append(("?", a, b))
            expected.append(sum(a <= value <= b for value in pay))
    return lines((len(pay), len(queries)), initial, *queries), expected


def range_intervals(rng, index):
    values = sample_values(rng, index)
    queries, expected = [], []
    for step in range(20):
        left, right = bounds(rng, len(values), step)
        low, high = sorted(rng.choices([1, 10**9, values[-1], rng.randint(1, 17)], k=2))
        queries.append((left + 1, right, low, high))
        expected.append(sum(low <= value <= high for value in values[left:right]))
    return lines((len(values), len(queries)), values, *queries), expected


def increasing(rng, index):
    values = sample_values(rng, index)
    if index % 5 == 0:
        values.sort(reverse=True)
    queries, expected = [], []
    for step in range(24):
        left, right = bounds(rng, len(values), step)
        data = values[left:right]
        queries.append((left + 1, right))
        expected.append(sum(accumulate(data, max)) - sum(data))
    return lines((len(values), len(queries)), values, *queries), expected


def movies(rng, index):
    count = 1 if index == 0 else rng.randint(2, 9)
    films = [tuple(sorted(rng.sample(range(1, 18), 2))) for _ in range(count)]
    schedules = []
    for mask in range(1, 1 << count):
        ordered = sorted(film for i, film in enumerate(films) if (mask >> i) & 1)
        if all(finish <= start for (_, finish), (start, _) in zip(ordered, ordered[1:])):
            schedules.append((ordered[0][0], ordered[-1][1], len(ordered)))
    queries = [(1, 20), (17, 18), *[tuple(sorted(rng.sample(range(1, 21), 2))) for _ in range(16)]]
    expected = [max((count for start, finish, count in schedules if low <= start and finish <= high),
                    default=0) for low, high in queries]
    return lines((len(films), len(queries)), *films, *queries), expected


def copies(rng, index):
    initial = sample_values(rng, index)
    arrays = [initial.copy()]
    queries, expected = [], []
    for step in range(36):
        which = rng.randrange(len(arrays))
        if step % 7 in {0, 3}:
            queries.append((3, which + 1))
            arrays.append(arrays[which].copy())
        elif step % 3 == 1:
            position = rng.randrange(len(initial))
            value = rng.choice((1, 10**9, rng.randint(1, 30)))
            queries.append((1, which + 1, position + 1, value))
            arrays[which][position] = value
        else:
            left, right = bounds(rng, len(initial), step)
            queries.append((2, which + 1, left + 1, right))
            expected.append(sum(arrays[which][left:right]))
    return lines((len(initial), len(queries)), initial, *queries), expected


def missing_coin(rng, index):
    values = sample_values(rng, index)
    if index % 4 == 0:
        values = [1 << bit for bit in range(len(values))]
        rng.shuffle(values)
    queries, expected = [], []
    for step in range(14):
        left, right = bounds(rng, len(values), step)
        possible = {0}
        for coin in values[left:right]:
            possible |= {total + coin for total in possible}
        missing = 1
        while missing in possible:
            missing += 1
        queries.append((left + 1, right))
        expected.append(missing)
    return lines((len(values), len(queries)), values, *queries), expected
