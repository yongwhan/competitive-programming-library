# SPDX-License-Identifier: MIT
"""Independent judges for the six CSES line-oriented interactive protocols."""

from dataclasses import dataclass
from itertools import combinations
from queue import Empty, Full, Queue
import subprocess
from tempfile import TemporaryFile
from threading import Event, Thread, Timer
from time import monotonic
from typing import Callable

from .common import lines, save_failure


MAX_LINE = 16384


def require(condition, message):
    if not condition:
        raise ValueError(message)


class Conversation:
    """Read complete lines with a whole-session deadline, even on pipe platforms."""

    def __init__(self, process, timeout, transcript):
        self.process = process
        self.transcript = transcript
        self.deadline = monotonic() + timeout
        self.lines = Queue(maxsize=4)
        self.stopped = Event()
        self.expired = Event()
        self.thread = Thread(target=self.read_output, daemon=True)
        self.thread.start()
        # Killing the solver also unblocks a write when it stops reading replies.
        self.watchdog = Timer(timeout, self.expire)
        self.watchdog.daemon = True
        self.watchdog.start()

    def expire(self):
        if self.process.poll() is None:
            self.expired.set()
            self.process.kill()

    def read_output(self):
        while not self.stopped.is_set():
            line = self.process.stdout.readline(MAX_LINE + 1)
            while not self.stopped.is_set():
                try:
                    self.lines.put(line, timeout=0.1)
                    break
                except Full:
                    continue
            if not line or len(line) > MAX_LINE:
                return

    def read(self):
        remaining = self.deadline - monotonic()
        require(remaining > 0, "timed out waiting for a flushed line")
        try:
            line = self.lines.get(timeout=remaining)
        except Empty as error:
            raise ValueError("timed out waiting for a flushed line") from error
        require(not self.expired.is_set(), "timed out waiting for a flushed line")
        if self.transcript is not None and line:
            self.transcript.append(b"solver> " + line)
        return line

    def send(self, message):
        try:
            line = (message + "\n").encode("ascii")
            self.process.stdin.write(line)
            self.process.stdin.flush()
            if self.transcript is not None:
                self.transcript.append(b"judge> " + line)
        except BrokenPipeError as error:
            if self.expired.is_set():
                raise ValueError("timed out sending a judge reply") from error
            raise

    def query(self):
        raw = self.read()
        require(raw, "submission exited before solving the case")
        require(len(raw) <= MAX_LINE and raw.endswith(b"\n"), "invalid or overlong protocol line")
        fields = raw.decode("ascii").split()
        require(fields, "empty protocol line")
        return fields

    def finish(self):
        require(not self.read(), "extra output after the terminal answer")
        code = self.process.wait(timeout=max(0, self.deadline - monotonic()))
        require(code == 0, f"submission exited with status {code}")

    def close(self):
        self.stopped.set()
        self.watchdog.cancel()
        if self.process.poll() is None:
            self.process.kill()
        self.process.wait()
        self.watchdog.join()
        self.thread.join()
        try:
            self.process.stdin.close()
        except BrokenPipeError:
            pass
        self.process.stdout.close()


@dataclass
class Scenario:
    initial: str
    answer: tuple[int, ...]
    budget: int
    reply: Callable[[list[str]], str]
    any_answer: bool = False
    finish_at_zero: bool = False


def play(command, scenario, timeout, failure=None):
    exchanges = 0
    last_line = []
    # Keeping stderr separate prevents a full pipe from blocking the solver.
    with TemporaryFile() as stderr:
        process = subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=stderr)
        transcript = [] if failure is not None else None
        channel = Conversation(process, timeout, transcript)
        try:
            if scenario.initial:
                channel.send(scenario.initial)
            while True:
                last_line = channel.query()
                if not scenario.finish_at_zero and last_line[0] == "!":
                    reported = tuple(map(int, last_line[1:]))
                    if scenario.any_answer:
                        require(len(reported) == 1 and reported[0] in scenario.answer,
                                "reported pair does not share a color")
                    else:
                        require(reported == scenario.answer, "incorrect terminal answer")
                    channel.finish()
                    return exchanges
                require(exchanges < scenario.budget, "query budget exceeded")
                exchanges += 1
                reply = scenario.reply(last_line)
                channel.send(reply)
                if scenario.finish_at_zero and reply == "0":
                    channel.finish()
                    return exchanges
        except (ValueError, OSError, subprocess.SubprocessError) as error:
            channel.close()
            stderr.seek(0)
            diagnostics = stderr.read(2000).decode("utf-8", errors="replace").strip()
            if failure is not None:
                stderr.seek(0)
                failure.update({"dialogue.log": b"".join(transcript), "stderr.txt": stderr.read()})
            detail = f" after {exchanges} queries"
            if last_line:
                detail += f"; last line: {' '.join(last_line)[:120]}"
            if diagnostics:
                detail += f"\n{diagnostics}"
            raise ValueError(f"{error}{detail}") from error
        finally:
            if not channel.stopped.is_set():
                channel.close()


def hidden_integer(data):
    target, = map(int, data.split())
    require(1 <= target <= 10**9, "hidden integer outside the task range")

    def reply(fields):
        require(len(fields) == 2 and fields[0] == "?", "expected '? probe'")
        probe = int(fields[1])
        require(1 <= probe <= 10**9, "probe outside the task range")
        return "YES" if probe < target else "NO"

    return Scenario("", (target,), 30, reply)


def parse_permutation(data):
    n, *hidden = map(int, data.split())
    require(1 <= n <= 1000 and sorted(hidden) == list(range(1, n + 1)), "invalid hidden permutation")
    return n, hidden


def hidden_permutation(data):
    n, hidden = parse_permutation(data)

    def reply(fields):
        require(len(fields) == 3 and fields[0] == "?", "expected '? i j'")
        i, j = map(int, fields[1:])
        require(1 <= i <= n and 1 <= j <= n, "comparison index outside the permutation")
        return "YES" if hidden[i - 1] < hidden[j - 1] else "NO"

    return Scenario(str(n), tuple(hidden), 10000, reply)


def k_th_highest_score(data):
    n, k, *scores = map(int, data.split())
    require(1 <= n <= 10**5 and 1 <= k <= 2 * n, "invalid score dimensions")
    require(len(scores) == len(set(scores)) == 2 * n and all(1 <= s <= 10**9 for s in scores),
            "scores must be distinct and within the task range")
    countries = {"F": sorted(scores[:n], reverse=True), "S": sorted(scores[n:], reverse=True)}

    def reply(fields):
        require(len(fields) == 2 and fields[0] in countries, "expected 'F i' or 'S i'")
        rank = int(fields[1])
        require(1 <= rank <= n, "score rank outside the country list")
        return str(countries[fields[0]][rank - 1])

    return Scenario(f"{n} {k}", (sorted(scores, reverse=True)[k - 1],), 100, reply)


def permuted_binary_strings(data):
    n, hidden = parse_permutation(data)

    def reply(fields):
        require(len(fields) == 2 and fields[0] == "?", "expected '? bits'")
        bits = fields[1]
        require(len(bits) == n and set(bits) <= {"0", "1"}, "invalid probe string")
        return "".join(bits[i - 1] for i in hidden)

    return Scenario(str(n), tuple(hidden), 10, reply)


def colored_chairs(data):
    colors = data.strip()
    n = len(colors)
    require(3 <= n <= 200000 and n % 2 and set(colors) <= {"R", "B"}, "invalid odd chair cycle")
    matches = tuple(i + 1 for i in range(n) if colors[i] == colors[(i + 1) % n])

    def reply(fields):
        require(len(fields) == 2 and fields[0] == "?", "expected '? i'")
        chair = int(fields[1])
        require(1 <= chair <= n, "chair index outside the cycle")
        return colors[chair - 1]

    return Scenario(str(n), matches, 20, reply, any_answer=True)


def inversion_count(values):
    if len(values) <= 24:
        return sum(left > right for left, right in combinations(values, 2))
    # Compute the entire new permutation's inversion count independently of
    # the solver's prefix-reversal formula. Values are a permutation of 1..n.
    tree = [0] * (len(values) + 1)
    count = 0
    for value in reversed(values):
        index = value - 1
        while index:
            count += tree[index]
            index -= index & -index
        while value < len(tree):
            tree[value] += 1
            value += value & -value
    return count


def inversion_sorting(data):
    n, hidden = parse_permutation(data)

    def reply(fields):
        require(len(fields) == 2, "expected two reversal endpoints")
        left, right = map(int, fields)
        require(1 <= left <= right <= n, "invalid reversal range")
        hidden[left - 1:right] = reversed(hidden[left - 1:right])
        return str(inversion_count(hidden))

    return Scenario(str(n), tuple(range(1, n + 1)), 4 * n, reply, finish_at_zero=True)


def generated_permutation(rng, case, maximum):
    n = 1 if case % 16 == 0 else rng.randint(2, maximum)
    order = list(range(1, n + 1))
    if case % 8 == 1:
        order.reverse()
    elif case % 8 != 2:
        rng.shuffle(order)
    return f"{n}\n" + " ".join(map(str, order)) + "\n"


def generated_scores(rng, case):
    n = 1 if case % 16 == 0 else rng.randint(2, 64)
    k = rng.choice([1, n, 2 * n]) if case % 3 == 0 else rng.randint(1, 2 * n)
    values = rng.sample(range(1, 10**9 + 1), 2 * n)
    return f"{n} {k}\n" + " ".join(map(str, values)) + "\n"


def generated_chairs(rng, case):
    n = 2 * rng.randint(1, 70) + 1
    if case % 3 == 0:
        # Exactly one matching pair, rotated to include the wrap edge.
        base = "RB" * (n // 2) + "R"
        shift = rng.randrange(n)
        return base[shift:] + base[:shift]
    return "".join(rng.choices("RB", k=n))


JUDGES = {
    "cses_hidden_integer": hidden_integer,
    "cses_hidden_permutation": hidden_permutation,
    "cses_k_th_highest_score": k_th_highest_score,
    "cses_permuted_binary_strings": permuted_binary_strings,
    "cses_colored_chairs": colored_chairs,
    "cses_inversion_sorting": inversion_sorting,
}

GENERATORS = {
    "cses_hidden_integer": lambda rng, case: str([1, 10**9, rng.randint(1, 10**9)][case % 3]),
    "cses_hidden_permutation": lambda rng, case: generated_permutation(rng, case, 70),
    "cses_k_th_highest_score": generated_scores,
    "cses_permuted_binary_strings": lambda rng, case: generated_permutation(rng, case, 100),
    "cses_colored_chairs": generated_chairs,
    "cses_inversion_sorting": lambda rng, case: generated_permutation(rng, case, 22),
}


def run_fixture(name, binary, input_file, expected_file, timeout):
    scenario = JUDGES[name](input_file.read_text())
    expected = tuple(map(int, expected_file.read_text().split()))
    require(scenario.answer == expected, f"{expected_file.name}: fixture answer disagrees with the judge")
    play([binary], scenario, timeout)
    print(f"PASS {input_file.name}")


def run_generated(name, binary, rng, cases, seed, timeout, case_index=None, failure_dir=None):
    for case in range(cases):
        data = GENERATORS[name](rng, case)
        if case_index is not None and case != case_index:
            continue
        scenario = JUDGES[name](data)
        failure = {} if failure_dir is not None else None
        try:
            play([binary], scenario, timeout, failure)
        except ValueError as error:
            suffix = ""
            if failure is not None:
                failure.update({"judge.in": data.encode("utf-8"), "expected.out": lines(scenario.answer).encode("utf-8")})
                suffix = save_failure(failure_dir, name, seed, case, error, failure, interactive=True)
            raise ValueError(
                f"{name} oracle seed {seed}, case {case}: {error}\nHidden judge data:\n{data}{suffix}"
            ) from error
    if case_index is None:
        print(f"{name}: {cases} interactive oracle cases passed.")
    else:
        print(f"{name}: interactive oracle seed {seed}, case {case_index} passed.")
