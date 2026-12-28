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
