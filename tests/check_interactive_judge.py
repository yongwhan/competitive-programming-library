#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check interactive runner acceptance and failure paths."""

import random
import sys
import unittest

from adapter_oracles import cses_interactive as judge


class InteractiveJudgeTests(unittest.TestCase):
    def solver(self, code, scenario=None, timeout=2):
        return judge.play(
            [sys.executable, "-E", "-c", code],
            scenario or judge.hidden_integer("7"),
            timeout,
        )

    def test_dialogue(self):
        self.assertEqual(self.solver("""
print("? 6", flush=True)
assert input() == "YES"
print("? 7", flush=True)
assert input() == "NO"
print("! 7", flush=True)
"""), 2)

    def test_inversion_judge_needs_zero_before_exit(self):
        started = judge.inversion_sorting("3\n3 1 2")
        self.assertEqual(self.solver("""
assert input() == "3"
print("1 2", flush=True)
assert input() == "1"
print("2 3", flush=True)
assert input() == "0"
""", started), 2)
        with self.assertRaisesRegex(ValueError, "before solving"):
            self.solver('input()', judge.inversion_sorting("3\n3 1 2"))

    def test_query_limit(self):
        with self.assertRaisesRegex(ValueError, "query budget exceeded"):
            self.solver('for i in range(31):\n print("? 7", flush=True)\n input()')

    def test_out_of_range(self):
        with self.assertRaisesRegex(ValueError, "outside the task range"):
            self.solver('print("? 0", flush=True)')

    def test_missing_flush(self):
        with self.assertRaisesRegex(ValueError, "flushed line"):
            self.solver('import sys\nprint("? 7")\nsys.stdin.readline()', timeout=0.4)

    def test_timeout_while_sending_a_reply(self):
        scenario = judge.Scenario("", (7,), 1, lambda _: "x" * (1 << 20))
        with self.assertRaisesRegex(ValueError, "timed out sending a judge reply"):
            self.solver('import time\nprint("? 7", flush=True)\ntime.sleep(30)', scenario, timeout=0.4)

    def test_terminal_rules(self):
        with self.assertRaisesRegex(ValueError, "incorrect terminal answer"):
            self.solver('print("! 8", flush=True)')
        with self.assertRaisesRegex(ValueError, "extra output"):
            self.solver('print("! 7", flush=True)\nprint("? 7", flush=True)')
        with self.assertRaisesRegex(ValueError, "protocol line"):
            self.solver('print("! 7", end="", flush=True)')
        with self.assertRaisesRegex(ValueError, "flushed line"):
            self.solver('print("! 7", flush=True)\ninput()', timeout=0.4)

    def test_large_inversion_reference(self):
        rng = random.Random(7642)
        for _ in range(16):
            values = rng.sample(range(1, 75), 74)
            expected = sum(a > b for i, a in enumerate(values) for b in values[i + 1:])
            self.assertEqual(judge.inversion_count(values), expected)


if __name__ == "__main__":
    unittest.main()
