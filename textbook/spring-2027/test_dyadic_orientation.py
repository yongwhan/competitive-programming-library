"""Check the printed floating-point predicate against exact rational arithmetic."""
import argparse
from fractions import Fraction
import math
from pathlib import Path
import random
import struct
import subprocess
import tempfile

parser = argparse.ArgumentParser()
parser.add_argument("--compiler", default="clang++")
parser.add_argument("--release", action="store_true")
parser.add_argument("--boost-include", type=Path,
                    help="Boost include directory if outside the compiler search path")
args = parser.parse_args()
inc = Path(__file__).resolve().parent / "overleaf-upload-95-plus/course/reference"

source = r"""
#include "dyadic_orientation.h"
#include <array>
#include <cstring>
#include <iostream>
int main() {
    std::uint64_t first;
    while (std::cin >> first) {
        std::array<double, 6> x;
        for (size_t i = 0; i < x.size(); ++i) {
            std::uint64_t bits = first;
            if (i) std::cin >> bits;
            std::memcpy(&x[i], &bits, sizeof(bits));
        }
        auto sign = course_ref::orientation_filter(x[0],x[1],x[2],x[3],x[4],x[5]);
        std::cout << sign.value_or(2) << ' '
                  << course_ref::dyadic_orientation(x[0],x[1],x[2],x[3],x[4],x[5]) << '\n';
    }
}
"""

p = 2.0**27
tiny = math.ulp(0.0)
huge = float.fromhex("0x1.fffffffffffffp+1023")
rows = [
    (0,0,p+1,p,p,p-1),
    (tiny,0,1,1,2,2),
    (0,0,tiny,0,0,tiny),
    (-huge,-huge,huge,-huge,-huge,huge),
    (1,1,2,2,3,3),
    (-0.0,+0.0,-0.0,+0.0,1,1),
    (0,0,1,0,0,1),
]
rng = random.Random(10227)
for _ in range(3000):
    rows.append(tuple(math.ldexp(rng.uniform(-1,1),rng.randint(-195,195))
                      for _ in range(6)))
for _ in range(2000):
    values = []
    while len(values) < 6:
        x, = struct.unpack(">d",rng.getrandbits(64).to_bytes(8,"big"))
        if math.isfinite(x):
            values.append(x)
    rows.append(tuple(values))
for _ in range(2000):
    dx, dy = rng.randint(1,1000000), rng.randint(1,1000000)
    scale = 2.0**rng.randint(-500,500)
    x, y = 7*dx*scale, 7*dy*scale
    rows.append((0,0,dx*scale,dy*scale,x,math.nextafter(y,math.inf)))
rows += [(a,b,e,f,c,d) for a,b,c,d,e,f in rows[:100]]

def oracle(row):
    ax,ay,bx,by,cx,cy = map(Fraction,row)
    det = (bx-ax)*(cy-ay)-(by-ay)*(cx-ax)
    return (det>0)-(det<0)


with tempfile.TemporaryDirectory() as temp:
    src, exe = Path(temp)/"test.cpp", Path(temp)/"test"
    src.write_text(source)
    flags = ["-O2"] if args.release else ["-O1", "-g", "-fsanitize=address,undefined",
                                         "-fno-sanitize-recover=all"]
    boost = ["-isystem", str(args.boost_include)] if args.boost_include else []
    subprocess.run([args.compiler,"-std=c++17","-Wall","-Wextra","-Werror",
                    "-ffp-contract=off", "-fno-fast-math", *flags,
                    *boost, "-I", str(inc), str(src),
                    "-o", str(exe)], check=True)
    data = "\n".join(" ".join(str(int.from_bytes(struct.pack(">d",x),"big"))
                              for x in row) for row in rows) + "\n"
    output = subprocess.check_output([str(exe)],input=data,text=True).splitlines()
    assert len(rows) == len(output)
    fast = 0
    for row, line in zip(rows, output):
        filt, actual = map(int,line.split())
        want = oracle(row)
        assert actual == want and filt in (2,want), (row,filt,actual,want)
        fast += filt != 2
    assert output[:4] == ["2 -1","2 -1","2 1","2 1"]
    assert 0 < fast < len(rows)
print(f"{len(rows)} exact binary64 comparisons, including {fast} certified fast results")
