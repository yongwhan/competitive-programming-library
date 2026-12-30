# SPDX-License-Identifier: MIT
"""Exact cell, pair, and parametric models for integer geometry."""

from fractions import Fraction
from itertools import combinations, product
from math import isfinite, sqrt

from .common import lines


def cses_area_of_rectangles(rng, index):
    rectangles = []
    for _ in range(rng.randint(1, 13)):
        x0, x1 = sorted(rng.sample(range(-8, 9), 2))
        y0, y1 = sorted(rng.sample(range(-8, 9), 2))
        rectangles.append((x0, y0, x1, y1))
    if index % 3 == 0:
        rectangles += [rectangles[0], (9, 9, 10, 10)]
    covered = {(x, y) for x0, y0, x1, y1 in rectangles
               for x in range(x0, x1) for y in range(y0, y1)}
    scale = 100_000 if index % 5 == 0 else 1
    data = lines(len(rectangles), *((x0 * scale, y0 * scale, x1 * scale, y1 * scale)
                                   for x0, y0, x1, y1 in rectangles))
    return data, [len(covered) * scale**2]


def cses_orthogonal_intersections(rng, index):
    # Unique lines within each orientation. Even endpoints and odd crossing
    # coordinates keep all crossings in the strict interiors.
    rows = rng.sample(range(-13, 14, 2), rng.randint(1, 12))
    cols = rng.sample(range(-13, 14, 2), rng.randint(1, 12))
    horizontal = [(a, y, b, y) for y in rows
                  for a, b in [sorted(rng.sample(range(-14, 15, 2), 2))]]
    vertical = [(x, a, x, b) for x in cols
                for a, b in [sorted(rng.sample(range(-14, 15, 2), 2))]]
    if index % 5 == 0:
        horizontal = []
    count = sum(x0 < x < x1 and y0 < y < y1
                for x0, y, x1, _ in horizontal for x, y0, _, y1 in vertical)
    segments = horizontal + vertical
    rng.shuffle(segments)
    return lines(len(segments), *segments), [count]


def staircase(rng, index):
    heights = [rng.randint(1, 7) for _ in range(rng.randint(2, 10))]
    width = len(heights)
    vertices = [(0, 0), (2 * width, 0), (2 * width, 2 * heights[-1])]
    for x in range(width - 1, 0, -1):
        if heights[x] != heights[x - 1]:
            vertices.extend(((2 * x, 2 * heights[x]), (2 * x, 2 * heights[x - 1])))
    vertices.append((0, 2 * heights[0]))
    cells = {(x, y) for column, height in enumerate(heights) for x in (2 * column, 2 * column + 1)
             for y in range(2 * height)}
    scale = 10_000_000 if index % 7 == 0 else 1
    dx, dy = rng.randint(-10, 10), rng.randint(-10, 10)

    def transform(point):
        x, y = point
        # A shear has determinant one. Reflection and reversal cover both windings.
        return ((x + y) * scale + dx, (-y if index % 2 else y) * scale + dy)

    pivot = rng.randrange(len(vertices))
    vertices = vertices[pivot:] + vertices[:pivot]
    if index % 4 == 0:
        vertices.reverse()
    return vertices, cells, scale, transform


def cses_polygon_area(rng, index):
    vertices, cells, scale, transform = staircase(rng, index)
    return lines(len(vertices), *map(transform, vertices)), [2 * len(cells) * scale**2]


def cses_point_in_polygon(rng, index):
    vertices, cells, _, transform = staircase(rng, index)
    queries = list(vertices)
    queries += [(rng.randint(-3, 23), rng.randint(-3, 17)) for _ in range(25)]
    queries.extend([(0, 0), (1, 1), (-1, 1)])
    result = []
    for x, y in queries:
        adjacent = sum((x + dx, y + dy) in cells for dx, dy in product((-1, 0), repeat=2))
        result.append("INSIDE" if adjacent == 4 else "BOUNDARY" if adjacent else "OUTSIDE")
    return lines((len(vertices), len(queries)), *map(transform, vertices), *map(transform, queries)), result


def cross(a, b):
    return a[0] * b[1] - a[1] * b[0]


def difference(a, b):
    return a[0] - b[0], a[1] - b[1]


def on_segment(point, a, b):
    return cross(difference(point, a), difference(b, a)) == 0 and all(
        min(x, y) <= value <= max(x, y) for value, x, y in zip(point, a, b)
    )


def segment_intersection(a, b, c, d):
    first, second, offset = difference(b, a), difference(d, c), difference(c, a)
    determinant = cross(first, second)
    if determinant == 0:
        return any((on_segment(a, c, d), on_segment(b, c, d),
                    on_segment(c, a, b), on_segment(d, a, b)))
    t = Fraction(cross(offset, second), determinant)
    u = Fraction(cross(offset, first), determinant)
    return 0 <= t <= 1 and 0 <= u <= 1


def cses_segment_intersection(rng, index):
    points = list(product(range(-4, 5), repeat=2))
    pairs = [rng.sample(points, 4) for _ in range(20)]
    a, b, c, d = [(x, x) for x in rng.sample(range(-10, 11), 4)]
    pairs.extend(((a, b, c, d), (a, b, a, c)))
    pairs.append(((-1, 0), (1, 0), (0, -1), (0, 1)))
    scale = 100_000_000 if index % 5 == 0 else 1
    data = lines(len(pairs), *((coord * scale for point in pair for coord in point)
                               for pair in pairs))
    return data, ["YES" if segment_intersection(*pair) else "NO" for pair in pairs]


def aoj_convex_polygon_queries(rng, index):
    if index % 3 == 0:
        data, expected = cses_point_in_polygon(rng, index)
        first, *points = data.splitlines()
        n, q = map(int, first.split())
        classification = {"OUTSIDE": 0, "BOUNDARY": 1, "INSIDE": 2}
        return lines(n, *points[:n], q, *points[n:]), [classification[value] for value in expected]

    width, height = rng.randint(2, 15), rng.randint(2, 15)
    shift_x, shift_y = rng.randint(-20, 20), rng.randint(-20, 20)
    shear = rng.randint(-4, 4)

    def transform(point):
        x, y = point
        return x + shear * y + shift_x, y + shift_y

    polygon = [(0, 0), (width, 0), (width, height), (0, height)]
    if index % 5 == 0:
        polygon.insert(1, (1, 0))
    if index % 2 == 0:
        polygon.reverse()
    pivot = rng.randrange(len(polygon))
    polygon = polygon[pivot:] + polygon[:pivot]
    queries = [*polygon, (-1, 0), (width + 1, 0), (1, 1), (width, height - 1)]
    queries += [(rng.randint(-2, width + 2), rng.randint(-2, height + 2)) for _ in range(24)]
    expected = [2 if 0 < x < width and 0 < y < height else
                1 if 0 <= x <= width and 0 <= y <= height else 0 for x, y in queries]
    return lines(len(polygon), *map(transform, polygon), len(queries), *map(transform, queries)), expected


def float_check(expected, output):
    values = list(map(float, output.split()))
    if len(values) != len(expected):
        raise ValueError(f"expected {len(expected)} coordinates or distances, got {len(values)}")
    for index, (value, answer) in enumerate(zip(values, expected)):
        if not isfinite(value) or abs(value - answer) > 1e-8:
            raise ValueError(f"output index {index}: expected {answer}, got {value}")


def aoj_segment_distance(rng, index):
    axis = range(-15, 16)
    points = list(product(axis, repeat=2))
    pairs = [rng.sample(points, 4) for _ in range(22)]
    pairs += [
        [(-1, 0), (1, 0), (0, -1), (0, 1)],
        [(0, 0), (2, 0), (2, 0), (4, 0)],
        [(0, 0), (1, 0), (2, 0), (4, 0)],
        [(0, 0), (3, 0), (1, 1), (3, 1)],
    ]
    if index % 4 == 0:
        pairs.append([(1, 1), (1, 1), (-1, -1), (2, -1)])

    def squared_to_segment(point, a, b):
        direction = difference(b, a)
        offset = difference(point, a)
        length = sum(coordinate**2 for coordinate in direction)
        dot_product = sum(x * y for x, y in zip(offset, direction))
        projection = max(0, min(1, Fraction(dot_product, length))) if length else 0
        return sum((x - projection * y)**2 for x, y in zip(offset, direction))

    expected = []
    for a, b, c, d in pairs:
        squared = 0 if segment_intersection(a, b, c, d) else min(
            squared_to_segment(a, c, d), squared_to_segment(b, c, d),
            squared_to_segment(c, a, b), squared_to_segment(d, a, b),
        )
        expected.append(sqrt(squared))
    data = lines(len(pairs), *((coordinate for point in pair for coordinate in point) for pair in pairs))
    return data, lambda output: float_check(expected, output)


def aoj_line_circle_intersection(rng, index):
    center = rng.randint(-30, 30), rng.randint(-30, 30)
    cx, cy = center
    radius = rng.randint(1, 40)
    lines_through_circle = [
        (cx, cy + radius, cx + 2, cy + radius),
        (cx + radius, cy + 2, cx + radius, cy - 2),
        (cx, cy + radius - 1, cx + 5, cy + radius - 1),
    ]
    for _ in range(16):
        dx, dy = rng.sample(range(-9, 10), 2)
        k = rng.randint(1, 5)
        lines_through_circle.append((cx - dx, cy - dy, cx + k * dx, cy + k * dy))
    if index % 2 == 0:
        lines_through_circle = [(bx, by, ax, ay) for ax, ay, bx, by in lines_through_circle]

    expected = []
    for ax, ay, bx, by in lines_through_circle:
        dx, dy = bx - ax, by - ay
        a = dx * dx + dy * dy
        b = dx * (ax - cx) + dy * (ay - cy)
        c = (ax - cx)**2 + (ay - cy)**2 - radius**2
        root = sqrt(b * b - a * c)
        x1, x2 = (-b - root) / a, (-b + root) / a
        first, second = sorted([(ax + dx * t, ay + dy * t) for t in (x1, x2)])
        expected.extend((*first, *second))
    data = lines((*center, radius), len(lines_through_circle), *lines_through_circle)
    return data, lambda output: float_check(expected, output)


def aoj_closest_points(rng, case):
    scale = 10**6
    bound = 100 * scale
    points = [(rng.randint(-bound, bound), rng.randint(-bound, bound))
              for _ in range(rng.randrange(2, 30))]
    if case % 4 == 0:
        points[:2] = [(-bound, bound), (-bound + 1, bound - 1)]
    elif case % 4 == 1:
        points[0] = points[1]
    elif case % 4 == 2:
        points = [(0, y) for _, y in points]
    squared = min((a - c)**2 + (b - d)**2 for (a, b), (c, d) in combinations(points, 2))
    expected = sqrt(squared) / scale

    def check(output):
        value, = map(float, output.split())
        if not isfinite(value) or value < 0 or abs(value - expected) >= 1e-6:
            raise ValueError(f"expected a distance within 1e-6 of {expected}")

    return lines(len(points), *((f"{x / scale:.6f}", f"{y / scale:.6f}") for x, y in points)), check


def cses_point_location_test(rng, index):
    points = list(product(range(-5, 6), repeat=2))
    triples = [rng.sample(points, 3) for _ in range(20)]
    triples.extend((((0, 1), (0, 0), (2, 0)), ((0, 0), (2, 2), (3, 3)),
                    ((-2, -2), (1, 1), (-2, -2))))
    factor = 200_000_000 if index % 5 == 0 else 1
    answers = []
    for (x, y), (u, v), (p, q) in triples:
        if u == x:
            deviation = (x - p) * (1 if v > y else -1)
        else:
            line_y = y + Fraction((v - y) * (p - x), u - x)
            deviation = (q - line_y) * (1 if u > x else -1)
        answers.append("LEFT" if deviation > 0 else "RIGHT" if deviation < 0 else "TOUCH")
    return lines(len(triples), *((x * factor for point in triple for x in point)
                                 for triple in triples)), answers


def cses_polygon_lattice_points(rng, index):
    if index % 3 == 0:
        a, b = rng.randint(1, 10), rng.randint(1, 10)
        interior = boundary = 0
        for x, y in product(range(a + 1), range(b + 1)):
            level = Fraction(x, a) + Fraction(y, b)
            interior += x > 0 and y > 0 and level < 1
            boundary += level == 1 or ((x == 0 or y == 0) and level < 1)
        return lines(3, (0, 0), (0, b), (a, 0)), [interior, boundary]
    vertices, cells, _, transform = staircase(rng, 1 + index % 6)
    interior = boundary = 0
    for x, y in product(range(21), range(15)):
        adjacent = sum((x + dx, y + dy) in cells for dx, dy in product((-1, 0), repeat=2))
        interior += adjacent == 4
        boundary += 0 < adjacent < 4
    return lines(len(vertices), *map(transform, vertices)), [interior, boundary]


def cses_minimum_euclidean_distance(rng, index):
    if index % 4 == 0:
        points = [(-10**9, -10**9), (10**9, 10**9)]
    else:
        count = rng.randint(2, 35)
        points = rng.sample(list(product(range(-10, 11), repeat=2)), count)
        if index % 4 == 1:
            points = [(4, y) for y in rng.sample(range(-10**9, 10**9 + 1), count)]
        elif index % 4 == 2:
            points = [(x * 10**8, y * 10**8) for x, y in points]
    best = min((x - u)**2 + (y - v)**2 for (x, y), (u, v) in combinations(points, 2))
    return lines(len(points), *points), [best]


def cses_convex_hull(rng, index):
    points = {(-4, -4), (4, -4), (4, 4), (-4, 4), (0, 4), (4, 0)}
    points.update(rng.sample(list(product(range(-6, 7), repeat=2)), rng.randint(0, 28)))
    if index % 4 == 0:
        points = {(10**8 * x, 10**8 * y) for x, y in points}
    points = sorted(points)
    boundary = set()
    for a, b in combinations(points, 2):
        signs = [cross(difference(b, a), difference(p, a)) for p in points]
        if min(signs) >= 0 or max(signs) <= 0:
            boundary.update(p for p, sign in zip(points, signs) if sign == 0)
    rng.shuffle(points)

    def check(output):
        values = list(map(int, output.split()))
        if not values or len(values) != 2 * values[0] + 1:
            raise ValueError("hull output length does not match its point count")
        actual = list(zip(values[1::2], values[2::2]))
        if len(set(actual)) != len(actual) or set(actual) != boundary:
            raise ValueError("hull must contain each supporting-line boundary point exactly once")

    return lines(len(points), *points), check


def cses_manhattan_distances(rng, index, *, maximum):
    points = rng.sample(list(product(range(-10, 11), repeat=2)), rng.randint(1, 30))
    if index % 3 == 0:
        points = [(-10**9, 10**9), (10**9, -10**9), *[(x * 10**7, y * 10**7) for x, y in points]]
    distances = lambda a, b: abs(a[0] - b[0]) + abs(a[1] - b[1])
    if maximum:
        expected, diameter = [], 0
        for i, point in enumerate(points):
            diameter = max(diameter, max((distances(other, point) for other in points[:i]), default=0))
            expected.append(diameter)
    else:
        expected = [sum(distances(a, b) for a, b in combinations(points, 2))]
    return lines(len(points), *points), expected


def cses_line_segments_trace(rng, index, *, full):
    m = rng.randint(2, 25)
    segments = []
    for _ in range(rng.randint(1, 20)):
        left, right = (0, m) if full else tuple(sorted(rng.sample(range(m + 1), 2)))
        slope = rng.randint(-20, 20)
        y = rng.randint(0, 50) + max(0, slope * (left - right))
        segments.append((left, y, right, y + slope * (right - left)))
    if not full and index % 5 == 0:
        segments = [(1, 0, 2, 1), (1, 2, 2, 1)]
    expected = []
    for x in range(m + 1):
        covering = [Fraction((right - x) * u + (x - left) * v, right - left)
                    for left, u, right, v in segments if left <= x <= right]
        expected.append(max(covering, default=-1))
    data = [(a, b) for _, a, _, b in segments] if full else segments
    return lines((len(segments), m), *data), expected


def cses_lines_and_queries(rng, index, *, full):
    operations, expected, inserted = [], [], []
    for step in range(37):
        if step % 3 == 1 or (step == 0 and full) or step % 7 == 6:
            a = rng.choice((-10**9, 10**9, rng.randint(-50, 50)))
            b = rng.choice((-10**9, 10**9, rng.randint(-50, 50)))
            if full:
                operations.append((1, a, b))
                inserted.append((a, b, 0, 100_000))
            else:
                left, right = sorted(rng.choices([0, 100_000, rng.randint(0, 15)], k=2))
                if index % 4 == 0:
                    right = left
                operations.append((1, a, b, left, right))
                inserted.append((a, b, left, right))
        else:
            x = rng.choice((0, 100_000, rng.randint(0, 15)))
            operations.append((2, x))
            values = [a * x + b for a, b, l, r in inserted if l <= x <= r]
            expected.append(max(values) if values else "NO")
    return lines(len(operations), *operations), expected


def cses_robot_path(rng, index):
    directions = {"U": (0, 1), "D": (0, -1), "L": (-1, 0), "R": (1, 0)}
    count = rng.randint(1, 45)
    if index % 5 == 0:
        moves = [(rng.choice("UR"), rng.randint(1, 9)) for _ in range(count)]
    elif index % 5 == 1:
        moves = [("R", 3), ("U", 3), ("L", 1), ("D", 5)]
    else:
        moves = [(rng.choice("UDLR"), rng.randint(1, 9)) for _ in range(count)]
    position = (0, 0)
    visited = {position}
    traveled = 0
    previous = None
    for direction, length in moves:
        dx, dy = directions[direction]
        if previous == (-dx, -dy):
            return lines(len(moves), *moves), [traveled]
        previous = dx, dy
        for _ in range(length):
            position = (position[0] + dx, position[1] + dy)
            traveled += 1
            if position in visited:
                return lines(len(moves), *moves), [traveled]
            visited.add(position)
    return lines(len(moves), *moves), [traveled]
