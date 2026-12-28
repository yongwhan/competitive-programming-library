# SPDX-License-Identifier: MIT
"""Small independent models and witness checks for CSES Additional Problems I."""

from collections import Counter, deque
from fractions import Fraction
from functools import lru_cache
from itertools import combinations, permutations, product
from math import gcd, isqrt, lcm, prod

from .common import MOD, lines


def matches(output, expected):
    assert output.split() == list(map(str, expected)), f"expected {expected}"


def is_subsequence(needle, haystack):
    items = iter(haystack)
    return all(any(wanted == actual for actual in items) for wanted in needle)


def check_shortest_subsequence(data, output):
    text = data.strip()
    tokens = output.split()
    assert len(tokens) == 1 and set(tokens[0]) <= set("ACGT"), "invalid DNA word"
    missing = tokens[0]
    assert not is_subsequence(missing, text), "returned word is present"
    for length in range(1, len(missing)):
        assert all(is_subsequence(word, text) for word in product("ACGT", repeat=length)), "shorter word is absent"


@lru_cache(None)
def board_distances():
    target = tuple(range(1, 10))
    edges = [(i, j) for i, j in combinations(range(9), 2)
             if abs(i // 3 - j // 3) + abs(i % 3 - j % 3) == 1]
    distances = {target: 0}
    pending = deque([target])
    while pending:
        state = pending.popleft()
        depth = distances[state] + 1
        working = list(state)
        for i, j in edges:
            working[i], working[j] = working[j], working[i]
            next_state = tuple(working)
            if next_state not in distances:
                distances[next_state] = depth
                pending.append(next_state)
            working[i], working[j] = working[j], working[i]
    return distances


@lru_cache(None)
def beautiful(n):
    return next((entry for entry in permutations(range(1, n + 1))
                 if all(abs(a - b) != 1 for a, b in zip(entry, entry[1:]))), None)


def bubble(values):
    result = list(values)
    for i in range(len(values) - 1):
        if result[i] > result[i + 1]:
            result[i], result[i + 1] = result[i + 1], result[i]
    return result


def exact_matrix_constraints(size, constraints):
    matrix = [[Fraction(int(left <= i <= right)) for i in range(1, size + 1)] + [Fraction(total)]
              for left, right, total in constraints]
    row = 0
    for col in range(size):
        pivot = next((r for r in range(row, len(matrix)) if matrix[r][col]), None)
        if pivot is None:
            continue
        matrix[row], matrix[pivot] = matrix[pivot], matrix[row]
        divisor = matrix[row][col]
        matrix[row] = [entry / divisor for entry in matrix[row]]
        for r in range(row + 1, len(matrix)):
            factor = matrix[r][col]
            matrix[r] = [entry - factor * leading for entry, leading in zip(matrix[r], matrix[row])]
        row += 1
    return all(any(values[:-1]) or values[-1] == 0 for values in matrix)


def water_transitions(a, b, x, y):
    # Enumerate every legal transfer amount, retaining only full/empty pours.
    yield "FILL A", a, y, a - x
    yield "FILL B", x, b, b - y
    yield "EMPTY A", 0, y, x
    yield "EMPTY B", x, 0, y
    for amount in range(1, min(x, b - y) + 1):
        if amount == x or y + amount == b:
            yield "MOVE A B", x - amount, y + amount, amount
    for amount in range(1, min(y, a - x) + 1):
        if amount == y or x + amount == a:
            yield "MOVE B A", x + amount, y - amount, amount


@lru_cache(None)
def water_costs(a, b):
    # Relax from every known state for as many steps as any simple path can use.
    costs = {(0, 0): 0}
    for _ in range((a + 1) * (b + 1) - 1):
        next_costs = costs.copy()
        for (x, y), cost in costs.items():
            for _, nx, ny, amount in water_transitions(a, b, x, y):
                if amount and cost + amount < next_costs.get((nx, ny), float("inf")):
                    next_costs[nx, ny] = cost + amount
        if next_costs == costs:
            break
        costs = next_costs
    return costs


def water_plan(a, b, target, output):
    report = output.strip().splitlines()
    best = min((cost for (x, _), cost in water_costs(a, b).items() if x == target), default=None)
    if best is None:
        matches(output, [-1])
        return
    assert report, "missing water plan"
    count, cost = map(int, report[0].split())
    assert cost == best and len(report) == count + 1, "nonminimum cost or wrong move count"
    x = y = moved = 0
    for line in report[1:]:
        choices = {op: (nx, ny, quantity) for op, nx, ny, quantity in water_transitions(a, b, x, y) if quantity}
        assert line in choices, f"illegal move {line}"
        x, y, quantity = choices[line]
        moved += quantity
    assert x == target and moved == best, "reported steps do not achieve the optimum"


def longest_common_length(first, second):
    table = [[0] * (len(second) + 1) for _ in range(len(first) + 1)]
    for i, a in enumerate(first, 1):
        for j, b in enumerate(second, 1):
            table[i][j] = table[i - 1][j - 1] + 1 if a == b else max(table[i - 1][j], table[i][j - 1])
    return table[-1][-1]


def inversion_count(values):
    return sum(a > b for a, b in combinations(values, 2))


@lru_cache(None)
def sorting_move_distances(n, operation):
    initial = tuple(range(1, n + 1))
    pending = deque([initial])
    distance = {initial: 0}
    while pending:
        values = pending.popleft()
        neighbors = []
        if operation <= 1:
            for i, j in combinations(range(n), 2):
                if operation == 0 and j != i + 1:
                    continue
                after = list(values)
                after[i], after[j] = after[j], after[i]
                neighbors.append(tuple(after))
        else:
            for i in (range(n) if operation == 2 else [0]):
                rest = values[:i] + values[i + 1:]
                for j in range(n):
                    neighbors.append(rest[:j] + (values[i],) + rest[j:])
        for new in neighbors:
            if new not in distance:
                distance[new] = distance[values] + 1
                pending.append(new)
    return distance


def sorting_sample_cost(values):
    # Exact enumeration of arbitrary swap paths is unnecessary for the larger
    # fixture. Count the labels in each cycle without relying on the C++ walk.
    n = len(values)
    order = tuple(range(1, n + 1))
    reached = [{i + 1, value} for i, value in enumerate(values)]
    parts = []
    for component in reached:
        for existing in parts[:]:
            if component & existing:
                component |= existing
                parts.remove(existing)
        parts.append(component)
    for k in range(n + 1):
        if is_subsequence(order[k:], values):
            suffix_moves = k
            break
    untouched = max(len(keep) for k in range(n + 1) for keep in combinations(values, k)
                    if tuple(sorted(keep)) == keep)
    return [inversion_count(values), n - len(parts), n - untouched, suffix_moves]


def letter_transitions(board):
    empty = board.index("..")
    for source in range(len(board) - 1):
        pair = board[source:source + 2]
        if "." in pair:
            continue
        result = list(board)
        result[empty:empty + 2] = pair
        result[source:source + 2] = ".."
        yield "".join(result)


@lru_cache(None)
def solvable_letter_boards(n):
    letters = "A" * (n - 1) + "B" * (n - 1)
    states = {letters[:i] + ".." + letters[i:] for i in range(len(letters) + 1)}
    queue = list(states)
    for board in queue:
        for move in letter_transitions(board):
            if move not in states:
                states.add(move)
                queue.append(move)
    return states


def validate_letter_game(n, board, output):
    report = output.strip().splitlines()
    assert report, "missing move count"
    count = int(report[0])
    if count == -1:
        assert len(report) == 1 and n <= 6 and board not in solvable_letter_boards(n), "a solution exists"
        return
    assert len(report) == count + 1 and 0 <= count <= 1000, "wrong move count"
    for move in report[1:]:
        assert move in letter_transitions(board), "illegal move"
        board = move
    letters = board.replace(".", "")
    assert letters == "".join(sorted(letters)), "unsorted final board"


def groups(tokens, width):
    assert len(tokens) % width == 0
    return [tokens[i:i + width] for i in range(0, len(tokens), width)]


def validate(name, data, output):
    tokens = data.split()
    if name == "shortest_subsequence":
        check_shortest_subsequence(data, output)
        return
    if name == "special_substrings":
        text = tokens[0]
        alphabet = set(text)
        answer = 0
        for i in range(len(text)):
            counts = Counter()
            for ch in text[i:]:
                counts[ch] += 1
                answer += len(counts) == len(alphabet) and len(set(counts.values())) == 1
        matches(output, [answer])
        return
    if name == "letter_pair_move_game":
        validate_letter_game(int(tokens[0]), tokens[1], output)
        return
    if name == "bit_inversions":
        bits = list(tokens[0])
        answers = []
        for position in map(int, tokens[2:]):
            i = position - 1
            bits[i] = "0" if bits[i] == "1" else "1"
            current = best = 0
            previous = None
            for bit in bits:
                current = current + 1 if bit == previous else 1
                previous = bit
                best = max(best, current)
            answers.append(best)
        matches(output, answers)
        return
    if name == "maximum_building_i":
        rows, cols = map(int, tokens[:2])
        grid = tokens[2:]
        answer = 0
        for top in range(rows):
            for bottom in range(top, rows):
                for left in range(cols):
                    for right in range(left, cols):
                        if all(grid[r][c] == "." for r in range(top, bottom + 1) for c in range(left, right + 1)):
                            answer = max(answer, (bottom - top + 1) * (right - left + 1))
        matches(output, [answer])
        return

    values = list(map(int, tokens))
    n, *tail = values
    if name == "distinct_values_sum":
        matches(output, [sum(len(set(tail[a:b])) for a in range(n) for b in range(a + 1, n + 1))])
    elif name == "distinct_values_splits":
        count = 0
        for mask in range(1 << (n - 1)):
            ends = [0] + [i for i in range(1, n) if mask >> (i - 1) & 1] + [n]
            count += all(len(set(tail[a:b])) == b - a for a, b in zip(ends, ends[1:]))
        matches(output, [count % MOD])
    elif name == "swap_game":
        matches(output, [board_distances()[tuple(values)]])
    elif name == "beautiful_permutation_ii":
        answer = beautiful(n)
        matches(output, answer if answer is not None else ["NO", "SOLUTION"])
    elif name == "multiplication_table":
        arranged = sorted(a * b for a in range(1, n + 1) for b in range(1, n + 1))
        matches(output, [arranged[len(arranged)//2]])
    elif name == "bubble_sort_rounds_i":
        target, rounds = sorted(tail), 0
        while tail != target:
            tail = bubble(tail)
            rounds += 1
        matches(output, [rounds])
    elif name == "bubble_sort_rounds_ii":
        count, *values = tail
        for _ in range(min(count, n)):
            values = bubble(values)
        matches(output, values)
    elif name in {"nearest_campsites_i", "nearest_campsites_ii"}:
        points = groups(tail[1:], 2)
        result = [min(abs(x - a) + abs(y - b) for a, b in points[:n]) for x, y in points[n:]]
        matches(output, [max(result)] if name.endswith("_i") else result)
    elif name == "advertisement":
        matches(output, [max(min(tail[a:b]) * (b - a) for a in range(n) for b in range(a + 1, n + 1))])
    elif name == "counting_lcm_arrays":
        answers = []
        for length, k in groups(tail, 2):
            divisors = [x for x in range(1, k + 1) if k % x == 0]
            counts = [1] * len(divisors)
            for _ in range(1, length):
                counts = [sum(count for x, count in zip(divisors, counts) if lcm(x, y) == k) % MOD for y in divisors]
            answers.append(sum(counts) % MOD)
        matches(output, answers)
    elif name == "square_subsets":
        count = 0
        for size in range(n + 1):
            for subset in combinations(tail, size):
                value = prod(subset)
                count += isqrt(value) ** 2 == value
        matches(output, [count % MOD])
    elif name == "subarray_sum_constraints":
        constraints = groups(tail[1:], 3)
        possible = exact_matrix_constraints(n, constraints)
        tokens = output.split()
        if not possible:
            matches(output, ["NO"])
            return
        assert tokens and tokens[0] == "YES", "consistent constraints rejected"
        created = list(map(int, tokens[1:]))
        assert len(created) == n and all(abs(x) <= 10**15 for x in created)
        assert all(sum(created[a - 1:b]) == target for a, b, target in constraints)
    elif name == "water_containers_moves":
        water_plan(*values, output)
    elif name == "water_containers_queries":
        answers = []
        for a, b, target in groups(tail, 3):
            if max(a, b) > 25:
                possible = target <= a and target % gcd(a, b) == 0
            else:
                possible = any(x == target for x, _ in water_costs(a, b))
            answers.append("YES" if possible else "NO")
        matches(output, answers)
    elif name == "stack_weights":
        balance = [0] * n
        answers = []
        for coin, side in groups(tail, 2):
            balance[coin - 1] = 1 if side == 1 else -1
            # A single dominant gap suffices to witness either possible ordering.
            equal_gaps = sum((i + 1) * value for i, value in enumerate(balance))
            differences = [equal_gaps + (n * n + 1) * sum(balance[i:]) for i in range(n)]
            answers.append(">" if min(differences) > 0 else "<" if max(differences) < 0 else "?")
        matches(output, answers)
    elif name == "maximum_average_subarrays":
        lengths = [max((Fraction(sum(tail[a:b]), b - a), b - a) for a in range(b))[1] for b in range(1, n + 1)]
        matches(output, lengths)
    elif name == "subsets_with_fixed_average":
        target, *arr = tail
        count = sum(sum(items) == target * size for size in range(1, n + 1) for items in combinations(arr, size))
        matches(output, [count % MOD])
    elif name == "two_array_average":
        best = max(Fraction(sum(tail[:a]) + sum(tail[n:n+b]), a + b)
                   for a in range(1, n + 1) for b in range(1, n + 1))
        a, b = map(int, output.split())
        assert 1 <= a <= n and 1 <= b <= n, "invalid prefix lengths"
        actual = Fraction(sum(tail[:a]) + sum(tail[n:n+b]), a + b)
        assert best - actual <= max(1, best) / 10**6, "nonoptimal average"
    elif name == "pyramid_array":
        ordered = sorted(tail)
        answer = n * (n - 1) // 2
        for mask in range(1 << (n - 1)):
            left = [x for i, x in enumerate(ordered[:-1]) if mask >> i & 1]
            right = [x for i, x in enumerate(ordered[:-1]) if not mask >> i & 1]
            construction = [*left, ordered[-1], *reversed(right)]
            answer = min(answer, inversion_count([construction.index(v) for v in tail]))
        matches(output, [answer])
    elif name == "permutation_subsequence":
        m, *entries = tail
        first, second = entries[:n], entries[n:n + m]
        size, *common = map(int, output.split())
        assert size == len(common) == longest_common_length(first, second), "incorrect LCS length"
        assert is_subsequence(common, first) and is_subsequence(common, second), "invalid LCS witness"
    elif name == "writing_numbers":
        counts = Counter()
        last = 0
        while True:
            counts.update(str(last + 1))
            if max(counts.values()) > n:
                break
            last += 1
        matches(output, [last])
    elif name == "sorting_methods":
        if n <= 6:
            key = tuple(tail)
            matches(output, [sorting_move_distances(n, kind)[key] for kind in range(4)])
        else:
            matches(output, sorting_sample_cost(tail))
    elif name == "cyclic_array":
        limit, *cycle = tail
        result = n
        for start in range(n):
            rotated = cycle[start:] + cycle[:start]
            dp = [0] + [n] * n
            for j in range(1, n + 1):
                dp[j] = min(dp[i] + 1 for i in range(j) if sum(rotated[i:j]) <= limit)
            result = min(result, dp[n])
        matches(output, [result])
    elif name == "list_of_sums":
        reconstructed = list(map(int, output.split()))
        assert len(reconstructed) == n and all(1 <= value <= 10**9 for value in reconstructed)
        assert Counter(a + b for a, b in combinations(reconstructed, 2)) == Counter(tail), "different pair sums"
    else:
        raise ValueError(f"unknown Additional Problems I adapter {name}")


def generate(name, rng, case):
    n = rng.randint(1, 9)
    small = [rng.randint(1, 5) for _ in range(n)]
    if name == "shortest_subsequence":
        return lines("".join(rng.choices("ACGT", k=rng.randint(1, 32))))
    if name == "special_substrings":
        return lines("".join(rng.choices("abcd"[:rng.randint(1, 4)], k=rng.randint(1, 30))))
    if name in {"distinct_values_sum", "distinct_values_splits", "bubble_sort_rounds_i",
                "advertisement", "maximum_average_subarrays"}:
        return lines(n, small)
    if name == "swap_game":
        board = rng.sample(range(1, 10), 9)
        return lines(*groups(board, 3))
    if name == "beautiful_permutation_ii":
        return lines(rng.randint(1, 10))
    if name == "multiplication_table":
        return lines(rng.randrange(1, 40, 2))
    if name == "bubble_sort_rounds_ii":
        return lines((n, rng.choice([0, rng.randint(1, n), 10**9])), small)
    if name in {"nearest_campsites_i", "nearest_campsites_ii"}:
        m = rng.randint(1, 9)
        points = rng.sample(list(product(range(1, 8), repeat=2)), n + m)
        return lines((n, m), *points)
    if name == "counting_lcm_arrays":
        cases = [(rng.randint(2, 12), rng.randint(1, 80)) for _ in range(4)]
        return lines(len(cases), *cases)
    if name == "square_subsets":
        return lines(n, [rng.randint(1, 60) for _ in range(n)])
    if name == "subarray_sum_constraints":
        original = [rng.randint(-10**9, 10**9) for _ in range(n)]
        constraints = []
        # Keep generated sums within the judge's range.
        original = [x // n for x in original]
        for _ in range(rng.randint(0, 15)):
            a = rng.randint(1, n)
            b = rng.randint(a, n)
            total = sum(original[a - 1:b])
            constraints.append((a, b, total))
        if constraints and case % 2 == 1:
            a, b, total = rng.choice(constraints)
            constraints.append((a, b, total + 1))
        return lines((n, len(constraints)), *constraints)
    if name == "water_containers_moves":
        a, b = rng.randint(1, 10), rng.randint(1, 10)
        return lines((a, b, rng.randint(1, a + 2)))
    if name == "water_containers_queries":
        checks = [(rng.randint(1, 20), rng.randint(1, 20), rng.randint(1, 23)) for _ in range(4)]
        return lines(len(checks), *checks)
    if name == "stack_weights":
        return lines(n, *((v, rng.randint(1, 2)) for v in rng.sample(range(1, n + 1), n)))
    if name == "subsets_with_fixed_average":
        return lines((n, rng.randint(1, 6)), small)
    if name == "two_array_average":
        second = [rng.choice([1, 4, rng.randint(1, 10**9)]) for _ in range(n)]
        return lines(n, small, second)
    if name == "pyramid_array":
        return lines(n, rng.sample(range(1, 50), n))
    if name == "permutation_subsequence":
        m = rng.randint(1, 11)
        return lines((n, m), rng.sample(range(1, n + 1), n), rng.sample(range(1, m + 1), m))
    if name == "bit_inversions":
        text = "".join(rng.choices("01", k=n))
        queries = rng.choices(range(1, n + 1), k=rng.randint(1, 15))
        return lines(text, len(queries), queries)
    if name == "writing_numbers":
        return lines(rng.randint(1, 200))
    if name == "letter_pair_move_game":
        n = rng.randint(1, 18)
        letters = ["A"] * (n - 1) + ["B"] * (n - 1)
        rng.shuffle(letters)
        gap = rng.randint(0, len(letters))
        return lines(n, "".join(letters[:gap]) + ".." + "".join(letters[gap:]))
    if name == "maximum_building_i":
        rows, cols = rng.randint(1, 7), rng.randint(1, 7)
        return lines((rows, cols), *("".join(rng.choices("..*", k=cols)) for _ in range(rows)))
    if name == "sorting_methods":
        n = rng.randint(1, 6)
        return lines(n, rng.sample(range(1, n + 1), n))
    if name == "cyclic_array":
        return lines((n, rng.randint(max(small), sum(small))), small)
    if name == "list_of_sums":
        n = rng.randint(3, 10)
        arr = rng.choices((1, 5, 5, 9, 10**9), k=n) if case % 3 == 0 else rng.choices(range(1, 25), k=n)
        sums = [a + b for a, b in combinations(arr, 2)]
        rng.shuffle(sums)
        return lines(n, sums)
    raise ValueError(f"unknown Additional Problems I adapter {name}")


def oracle(name, rng, case):
    data = generate(name, rng, case)
    return data, lambda output: validate(name, data, output)
