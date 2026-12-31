"""Check the two printed algorithms against explicit rotations and squares."""
import argparse
from pathlib import Path
import subprocess
import tempfile


SOURCE = r"""
#include "library/strings/rotation_and_squares.h"
#include <cassert>
#include <iostream>
#include <random>
#include <set>

using namespace std;

void check(const string& s) {
    int n = s.size(), best = 0;
    string doubled = s + s;
    for (int start = 1; start < n; ++start)
        if (doubled.compare(start, n, doubled, best, n) < 0) best = start;
    assert(cplib::least_rotation_index(s) == best);

    set<pair<int, int>> expected, actual;
    for (int start = 0; start < n; ++start)
        for (int p = 1; start + 2 * p <= n; ++p)
            if (s.compare(start, p, s, start + p, p) == 0) expected.emplace(start, p);
    cplib::square_groups(s, [&](int first, int last, int p) {
        assert(first >= 0 && first <= last && p > 0 && last + 2 * p <= n);
        for (int i = first; i <= last; ++i) assert(actual.emplace(i, p).second);
    });
    assert(actual == expected);
}

int main() {
    for (int n = 0; n <= 12; ++n)
        for (int mask = 0; mask < (1 << n); ++mask) {
            string text(n, 'a');
            for (int i = 0; i < n; ++i)
                if (mask & (1 << i)) text[i] = 'b';
            check(text);
        }
    mt19937 rng(1110);
    for (int test = 0; test < 1600; ++test) {
        string text(rng() % 65, 'a');
        for (auto& c : text) c += rng() % 5;
        check(text);
    }
    assert(cplib::least_rotation_index("acab") == 2);
    assert(cplib::least_rotation_index("baba") == 1);
    assert(cplib::least_rotation_index("bababa") == 1);
    assert(cplib::least_rotation_index("bcaabca") == 2);
    check("aaaaaa");
    set<pair<int,int>> rootGroups;
    cplib::square_groups("aaaaaa", [&](int first, int last, int p) {
        if (p == 2) rootGroups.emplace(first, last);
    });
    assert((rootGroups == set<pair<int,int>>{{0, 1}, {2, 2}}));
    rootGroups.clear();
    cplib::square_groups("aaaaaaaa", [&](int first, int last, int p) {
        if (p == 3) rootGroups.emplace(first, last);
    });
    assert((rootGroups == set<pair<int,int>>{{0, 1}, {2, 2}}));
    assert(cplib::least_rotation_index(string{char(250), char(128), char(0)}) == 2);
    string periodic;
    for (int i = 0; i < 500000; ++i) periodic += "ba";
    assert(cplib::least_rotation_index(periodic) == 1);
    const long long n = 200000;
    long long occurrences = 0;
    cplib::square_groups(string(n, 'a'), [&](int first, int last, int) {
        occurrences += last - first + 1;
    });
    assert(occurrences == n * n / 4);
    for (int height = 1; height <= 15; ++height) {
        const long long length = 1LL << height;
        long long groups = 0, starts = 0;
        cplib::square_groups(string(length, 'a'), [&](int first, int last, int) {
            ++groups;
            starts += last - first + 1;
        });
        assert(groups >= length * height / 2 && groups <= length * height);
        assert(starts == length * length / 4);
    }
    for (int length = 1; length <= 65; ++length) {
        long long starts = 0;
        cplib::square_groups(string(length, 'a'), [&](int first, int last, int) {
            starts += last - first + 1;
        });
        assert(starts == 1LL * length * length / 4);
    }
    cout << "15 recursion-height bounds and 65 even/odd occurrence totals passed\n";
    cout << "9791 explicit oracles, sample and tie traces, two scale cases\n";
}
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--release", action="store_true")
    parser.add_argument("--source-root", type=Path, default=Path(__file__).resolve().parent)
    args = parser.parse_args()
    root = args.source_root.resolve()
    for name in ("rotation_and_squares.h", "zfunc.h"):
        header = Path("library/strings") / name
        mirror = root / "overleaf-upload-95-plus" / header
        if mirror.is_file():
            assert (root / header).read_bytes() == mirror.read_bytes()
    flags = ["-O3"] if args.release else ["-O1", "-g", "-fsanitize=address,undefined"]
    with tempfile.TemporaryDirectory() as directory:
        source = Path(directory) / "check.cpp"
        binary = source.with_suffix("")
        source.write_text(SOURCE)
        subprocess.run([args.compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                        *flags, "-I", str(root), str(source), "-o", str(binary)],
                       check=True)
        subprocess.run([str(binary)], check=True)


if __name__ == "__main__":
    main()
