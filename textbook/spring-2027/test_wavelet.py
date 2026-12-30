"""Check window ranks and value counts in the printed wavelet matrix."""
import argparse
from pathlib import Path
import subprocess
import tempfile

parser = argparse.ArgumentParser()
parser.add_argument("--compiler", default="clang++")
parser.add_argument("--release", action="store_true")
args = parser.parse_args()
reference = Path(__file__).resolve().parent / "overleaf-upload-95-plus/course/reference"
source = r"""
#include "wavelet_reference.h"
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
using namespace std;

int main() {
    WaveletMatrix empty({});
    assert(empty.count_less(0,0,0) == 0);
    mt19937 rng(52854);
    auto draw = [&](int n) { return int(rng()%n); };
    long long orders = 0, counts = 0;
    for (int n = 1, words = 3; n <= 6; ++n, words *= 3) {
        for (int mask = 0; mask < words; ++mask) {
            vector<int> a(n);
            int code = mask;
            for (int& v : a) { v = code%3 - 1; code /= 3; }
            WaveletMatrix wave(a);
            for (int l = 0; l <= n; ++l) {
                for (int r = l; r <= n; ++r) {
                    vector<int> sorted(a.begin()+l,a.begin()+r);
                    sort(sorted.begin(),sorted.end());
                    for (int k = 0; k < r-l; ++k) {
                        assert(wave.kth(l,r,k) == sorted[k]);
                        ++orders;
                    }
                    for (int x = -2; x <= 2; ++x) {
                        for (int y = x; y <= 3; ++y) {
                            int want = count_if(sorted.begin(),sorted.end(),
                                                [&](int v){return x<=v && v<y;});
                            assert(wave.count_between(l,r,x,y) == want);
                            ++counts;
                        }
                    }
                }
            }
        }
    }
    {
        WaveletMatrix wave({INT_MIN, -1, INT_MAX, INT_MAX, 0});
        assert(wave.kth(0,5,0) == INT_MIN && wave.kth(1,5,3) == INT_MAX);
        assert(wave.count_less(0,5,INT_MIN) == 0);
        assert(wave.count_less(0,5,INT_MAX) == 3);
        assert(wave.count_between(0,5,INT_MIN,INT_MAX) == 3);
    }
    {
        vector<int> a(200000);
        iota(a.rbegin(),a.rend(),0);
        WaveletMatrix wave(a);
        for (int i = 0; i < 200000; ++i) {
            int l = draw(int(a.size())), r = draw(int(a.size()));
            if (l > r) swap(l,r);
            ++r;
            int k = draw(r-l);
            int x = draw(int(a.size())+100) - 50;
            int low = int(a.size()) - r, high = int(a.size()) - l;
            assert(wave.kth(l,r,k) == low+k);
            assert(wave.count_less(l,r,x) == max(0, min(x,high) - low));
        }
    }
    cout << orders << " exhaustive order statistics, " << counts
         << " exhaustive count queries, and 200000 large paired queries passed\n";
}
"""
with tempfile.TemporaryDirectory() as tmp:
    cpp = Path(tmp) / "wavelet.cpp"
    exe = cpp.with_suffix("")
    cpp.write_text(source)
    flags = ["-O2"] if args.release else [
        "-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
    ]
    subprocess.run([args.compiler, "-std=c++17", *flags, "-I", str(reference),
                    str(cpp), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
