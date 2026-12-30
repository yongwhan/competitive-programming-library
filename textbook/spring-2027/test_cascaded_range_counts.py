"""Check the textbook's cascaded range counts against independent models."""

import argparse
import os
from pathlib import Path
import subprocess
import tempfile


SOURCE = r"""
#include "cascaded_range_counts.h"

#include <array>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <vector>

constexpr int kMin = std::numeric_limits<int>::min();
constexpr int kMax = std::numeric_limits<int>::max();
constexpr std::array<int, 5> kPattern{kMin, -1, 0, 7, kMax};
constexpr std::array<int, 9> kBounds{kMin, kMin + 1, -2, -1, 0, 1, 7, kMax - 1, kMax};

void check(const CascadedRangeCounts& counts, int l, int r, int low, int high,
           int expected, int& comparisons) {
    ++comparisons;
    const int actual = counts.count_between(l, r, low, high);
    if (actual != expected) {
        std::cerr << "Positions [" << l << ',' << r << "), values [" << low << ',' << high
                  << "): expected " << expected << ", got " << actual << '\n';
        std::exit(1);
    }
}

int scan(const std::vector<int>& values, int l, int r, int low, int high) {
    int count = 0;
    for (int i = l; i < r; ++i) {
        count += low <= values[i] && values[i] < high;
    }
    return count;
}

void exhaustive(int& comparisons) {
    constexpr std::array<int, 4> alphabet{kMin, -1, 0, kMax};
    for (int n = 0, combinations = 1; n <= 5; ++n, combinations *= alphabet.size()) {
        for (int code = 0; code < combinations; ++code) {
            std::vector<int> values(n);
            int digits = code;
            for (auto& value : values) {
                value = alphabet[digits % alphabet.size()];
                digits /= alphabet.size();
            }
            const CascadedRangeCounts counts(values);
            for (int l = 0; l <= n; ++l) {
                for (int r = l; r <= n; ++r) {
                    for (const int low : kBounds) {
                        for (const int high : kBounds) {
                            check(counts, l, r, low, high, scan(values, l, r, low, high), comparisons);
                        }
                    }
                }
            }
        }
    }
}

void randomized(int& comparisons) {
    std::mt19937 random(117);
    std::uniform_int_distribution<int> value(-200, 200);
    for (int trial = 0; trial < 200; ++trial) {
        const int size = 1 + trial;
        std::vector<int> values(size);
        for (auto& element : values) {
            element = value(random);
        }
        const CascadedRangeCounts counts(values);
        std::uniform_int_distribution<int> position(0, size);
        for (int query = 0; query < 100; ++query) {
            const int first = position(random), last = position(random);
            const int l = std::min(first, last), r = std::max(first, last);
            const int low = value(random), high = value(random);
            check(counts, l, r, low, high, scan(values, l, r, low, high), comparisons);
        }
    }
}

void at_limit(int& comparisons) {
    constexpr int size = 200'000;
    constexpr int period = kPattern.size();
    std::vector<int> values(size);
    for (int i = 0; i < size; ++i) {
        values[i] = kPattern[i % period];
    }
    const CascadedRangeCounts counts(values);
    check(counts, 0, size, kMin, kMax, size - size / period, comparisons);
    check(counts, size, size, kMin, kMax, 0, comparisons);
    check(counts, size - 1, size, kMax - 1, kMax, 0, comparisons);

    const auto prefix = [](int end, int residue) {
        return (end + period - 1 - residue) / period;
    };
    for (int query = 0; query < 2'000; ++query) {
        const int l = query * 97 % size;
        const int r = l + query * 131 % (size - l + 1);
        const int low = kBounds[query % kBounds.size()];
        const int high = kBounds[query / kBounds.size() % kBounds.size()];
        int expected = 0;
        for (int i = 0; i < period; ++i) {
            if (low <= kPattern[i] && kPattern[i] < high) {
                expected += prefix(r, i) - prefix(l, i);
            }
        }
        check(counts, l, r, low, high, expected, comparisons);
    }
}

int main() {
    int comparisons = 0;
    exhaustive(comparisons);
    randomized(comparisons);
    at_limit(comparisons);
    std::cout << comparisons << " range-count comparisons passed, including the 200,000-position limit\n";
}
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default=os.environ.get("CXX", "clang++"))
    parser.add_argument("--release", action="store_true", help="check an optimized build without assertions")
    args = parser.parse_args()
    include = Path(__file__).resolve().parent / "overleaf-upload-95-plus/course/reference"
    flags = ["-O2", "-DNDEBUG"] if args.release else [
        "-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
    ]
    with tempfile.TemporaryDirectory(prefix="cascaded-range-counts-") as temporary:
        source = Path(temporary) / "test.cpp"
        binary = Path(temporary) / "test"
        source.write_text(SOURCE, encoding="utf-8")
        subprocess.run([args.compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                        "-pedantic", *flags, "-I", str(include), str(source), "-o", str(binary)], check=True)
        subprocess.run([str(binary)], check=True, timeout=60)


if __name__ == "__main__":
    main()
