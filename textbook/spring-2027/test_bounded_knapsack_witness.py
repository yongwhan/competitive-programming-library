"""Compare exact-weight values and copy witnesses against enumeration."""
import argparse
from pathlib import Path
import subprocess
import tempfile


SOURCE = r"""
#include "bounded_knapsack_witness.h"
#include <cassert>
#include <iostream>
#include <random>

using namespace std;
using namespace course_ref;

void check(const vector<BoundedItem>& items, int capacity) {
    vector<int> candidate(items.size());
    using Choice = pair<long long, vector<int>>;
    vector<optional<Choice>> best(capacity + 1);
    auto enumerate = [&](auto&& self, size_t i, int weight, long long value) -> void {
        if (i == items.size()) {
            Choice choice{-value, vector<int>(candidate.rbegin(), candidate.rend())};
            if (!best[weight] || choice < *best[weight]) best[weight] = choice;
            return;
        }
        auto [w,v,c] = items[i];
        for (int take = 0; take <= c && weight + take*w <= capacity; ++take) {
            candidate[i] = take;
            self(self,i+1,weight+take*w,value+take*v);
        }
    };
    enumerate(enumerate,0,0,0);
    ExactWeights layer(capacity + 1);
    layer[0] = 0;
    for (auto item : items)
        layer = bounded_item_choices(layer,item,[](int,int){});
    for (int x = 0; x <= capacity; ++x) {
        auto recovered = bounded_knapsack_choices(items,x);
        for (size_t block = 1; block <= items.size() + 2; ++block)
            assert(bounded_knapsack_checkpoint_choices(items,x,block) == recovered);
        assert(bool(recovered) == bool(best[x]));
        assert(bool(layer[x]) == bool(best[x]));
        if (best[x]) {
            assert(*layer[x] == -best[x]->first);
            assert(vector<int>(recovered->rbegin(),recovered->rend()) == best[x]->second);
        }
    }
}

int main() {
    mt19937 rng(919);
    int checks = 0;
    for (int trial = 0; trial < 2500; ++trial) {
        vector<BoundedItem> items(rng()%7);
        for (auto& item : items)
            item = {int(rng()%9), int(rng()%19)-9, int(rng()%5)};
        int capacity = rng()%24;
        check(items,capacity);
        checks += capacity + 1;
    }

    auto ties = bounded_knapsack_choices({{2,3,2},{2,3,2}},4);
    assert((ties && *ties == vector<int>{2,0}));
    check({{0,4,2},{0,0,5},{0,-3,1},{2,-9,2}},6);

    ExactWeights sparse(5);
    sparse[4] = 7;
    auto wide = bounded_item_choices(sparse,{1,-4000000000000000000LL,0},
        [](int x,int take){ assert(take == (x == 4 ? 0 : -1)); });
    assert(wide == sparse);
    sparse[4] = LLONG_MIN;
    assert(bounded_item_choices(sparse,{1,0,1},[](int,int){}) == sparse);

    auto signed_limit = bounded_knapsack_checkpoint_choices(
        {{1,LLONG_MIN,1},{0,0,3}},1,1);
    assert((signed_limit && *signed_limit == vector<int>{1,0}));
    auto boundary = bounded_knapsack_checkpoint_choices(
        {{0,5,2},{2,-4,1},{1,-2,2},{0,0,3}},2,2);
    assert((boundary && *boundary == vector<int>{2,1,0,0}));

    auto large = bounded_knapsack_choices({{1,-3,200000},{1,-3,200000},{0,5,2}},200000);
    assert((large && *large == vector<int>{200000,0,2}));
    auto large_replay = bounded_knapsack_checkpoint_choices(
        {{1,-3,200000},{1,-3,200000},{0,5,2}},200000,2);
    assert(large_replay == large);
    cout << checks << " exact-weight oracle queries, wide keys and a 200,000-weight test\n";
}
"""


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--compiler", default="clang++")
    parser.add_argument("--release", action="store_true")
    args = parser.parse_args()
    reference = Path(__file__).resolve().parent / "overleaf-upload-95-plus/course/reference"
    flags = ["-O3"] if args.release else ["-O1", "-g", "-fsanitize=address,undefined"]
    with tempfile.TemporaryDirectory() as directory:
        cpp = Path(directory) / "check.cpp"
        binary = cpp.with_suffix("")
        cpp.write_text("#include <climits>\n" + SOURCE)
        subprocess.run([args.compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                        *flags, "-I", str(reference), str(cpp), "-o", str(binary)], check=True)
        subprocess.run([str(binary)], check=True)


if __name__ == "__main__":
    main()
