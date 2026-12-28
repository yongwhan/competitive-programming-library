#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check booklet and bundled adapters against published judge data."""

import argparse
from decimal import Decimal
import hashlib
import json
import math
import os
from pathlib import Path, PurePosixPath
import shutil
import subprocess
import tarfile
import tempfile
import time
from http.client import IncompleteRead
from urllib.error import HTTPError, URLError
from urllib.request import urlopen
from zipfile import ZipFile

# The existing booklet harness adds the repository tools directory to sys.path.
from check_printed_source import adapter_lines
from bundle import bundle
from catalog import load
from icpc_reference import GEOMETRY_PROFILE, ROOT, read_profile, render_source


ROAD = (
    "wf2016testdata.tar.bz2",
    "https://icpc.global/worldfinals/problems/2016-ICPC-World-Finals/wf2016testdata.tar.bz2",
    "812b918cb8df0318882ab48af16279b514300c83aab6baec95e63da38383dcd6",
)
CHEESE = (
    "cheeseifyouplease.zip",
    "https://icpc-ecna.ysu.edu/PastResults/2019/cheeseifyouplease.zip",
    "bfad944ea3cd08af8eab50d2e75b8e615c7f46e2bdd29613b2cf323d55978e0a",
)

ABSTRACT_ART = (
    "abstractart.zip",
    "https://icpc-ecna.ysu.edu/PastResults/2017/abstractart.zip",
    "80ed588b6b50014ec807ef1b7e920930212470bb5f6659fda488e92da2ef1811",
)


BUNDLED_AOJ = {
    "longest_common_subsequence": (
        "ALDS1_10_C", 5, "2d6f7900be7b71b84464d3353f0433032eb0902762fb84b4e956f81dbd058c29",
    ),
    # AOJ publishes later DSL_2_G records as truncated previews.
    "range_add_range_sum": (
        "DSL_2_G", 10, "36a82520103131136428385cc145e1a26b46f4c3ea416219c2cb7345f71fe9d0",
    ),
    "shortest_path_negative_edges": (
        "GRL_1_B", 40, "b2e1dcd926838d9b7d345ceef27f1e6fcb7e92b3903e6a79a5cab2a7474a87f2",
    ),
}


def download(path, url, *, sha256=None):
    def verify_digest(file):
        if sha256 is None:
            return
        digest = hashlib.sha256()
        with file.open("rb") as data:
            for chunk in iter(lambda: data.read(1024 * 1024), b""):
                digest.update(chunk)
        if digest.hexdigest() != sha256:
            raise ValueError(f"{file}: unexpected archive SHA-256 for {url}")

    if path.exists():
        verify_digest(path)
        return path

    for attempt in range(3):
        try:
            with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as dest:
                temporary = Path(dest.name)
                try:
                    with urlopen(url, timeout=20) as source:
                        shutil.copyfileobj(source, dest)
                    dest.close()
                    verify_digest(temporary)
                    temporary.replace(path)
                finally:
                    temporary.unlink(missing_ok=True)
            return path
        except (URLError, TimeoutError, IncompleteRead, ConnectionError) as error:
            retryable = not isinstance(error, HTTPError) or error.code in (408, 429, 500, 502, 503, 504)
            if not retryable or attempt == 2:
                raise RuntimeError(f"{url}: download failed: {error}") from error
            delay = 2 ** attempt
            print(f"{url}: {error}; retrying in {delay}s", flush=True)
            time.sleep(delay)


def archive(cache, spec):
    name, url, expected = spec
    return download(cache / name, url, sha256=expected)


def road_files(path):
    with tarfile.open(path, "r|bz2") as data:
        for member in data:
            name = PurePosixPath(member.name)
            if (name.parts[:2] == ("wf2016testdata", "roadtimes")
                    and name.suffix in (".in", ".ans") and member.isfile()):
                with data.extractfile(member) as stream:
                    yield name, stream.read()


def zip_judge_files(path, problem):
    with ZipFile(path) as data:
        for item in data.namelist():
            name = PurePosixPath(item)
            if name.parts[:2] == (problem, "data") and name.suffix in (".in", ".ans"):
                yield name, data.read(item)


def aoj_files(cache, problem, count, expected):
    root = f"https://judgedat.u-aizu.ac.jp/testcases/{problem}"
    digest = hashlib.sha256()
    files = {}
    for serial in range(1, count + 1):
        path = download(cache / f"{problem}-{serial:02}.json", f"{root}/{serial}")
        record = json.loads(path.read_bytes())
        if record["problemId"] != problem or record["serial"] != serial:
            raise ValueError(f"{path}: unexpected AOJ judge case")
        for key, extension in (("in", "in"), ("out", "ans")):
            content = record[key].encode("utf-8")
            digest.update(len(content).to_bytes(8, "big"))
            digest.update(content)
            files[PurePosixPath(f"{serial:02}.{extension}")] = content
    if digest.hexdigest() != expected:
        raise ValueError(f"{problem}: unexpected judge data SHA-256")
    return files


def omnicircumnavigation_files(cache):
    url = ("https://raw.githubusercontent.com/google/coding-competitions-archive/"
           "87385db7dbd81b281225412b8ad496334536d016/codejam/2017/world_finals/"
           "omnicircumnavigation/data/secret")
    checksums = {
        "subtask1": (
            "0f2165f0424abfe4cc56e43d7384ab41f9c1065178220ed72a231f9092a3b59c",
            "2ed63e06954b1d1a705fde02bf92a632f30b3920474a1b91ed7942b9d57dd229",
        ),
        "subtask2": (
            "188b467af7acce69794dab97bf548c61c89c477701996e29e7972ea955224f80",
            "4763d34b8adbc482e2f8331165ea592a22c59bfac3d2d09c63e15f24f36e2a48",
        ),
    }
    files = {}
    for subtask, digests in checksums.items():
        for extension, digest in zip(("in", "ans"), digests):
            name = f"omnicircumnavigation-{subtask}.{extension}"
            spec = (name, f"{url}/{subtask}/1.{extension}", digest)
            files[PurePosixPath(name)] = archive(cache, spec).read_bytes()
    return files


def polycut_total_volume_files(cache):
    url = ("https://raw.githubusercontent.com/wangyenjen/icpc-xuzhou-2019/"
           "328b3a05dec588620d6a7258802f720505d543d5/problems/pD/data")
    digest = hashlib.sha256()
    files = {}
    for case in [*(f"{i:02}" for i in range(1, 12)), "sample1", "sample2"]:
        inputs = {}
        for extension in ("in", "out"):
            name = f"{case}.{extension}"
            path = download(cache / f"polycut-{name}", f"{url}/{name}")
            content = path.read_bytes()
            digest.update(len(content).to_bytes(8, "big"))
            digest.update(content)
            inputs[extension] = content
        # Integer vertices give an integer six-times-volume for the uncut hull.
        pieces = map(Decimal, inputs["out"].decode("ascii").split())
        six = 6 * sum(pieces)
        exact = round(six)
        if abs(six - exact) > Decimal("0.00001"):
            raise ValueError(f"Polycut/{case}: sum disagrees with the integer volume lattice")
        files[PurePosixPath(f"{case}.in")] = inputs["in"]
        files[PurePosixPath(f"{case}.ans")] = f"{exact}\n".encode("ascii")
    if digest.hexdigest() != "2027e2302d64d7ab531ed00a3bd2e243370f673554a6ec773521fbeac2a2faa8":
        raise ValueError("Polycut: unexpected judge data SHA-256")
    return files



def codecontests_files(name, counts):
    path = ROOT / "tests/fixtures" / f"{name}.codecontests.json"
    groups = json.loads(path.read_text(encoding="utf-8"))["cases"]
    files = {}
    for group, count in zip(("sample", "archived", "generated"), counts):
        records = groups[group]
        if len(records) != count:
            raise ValueError(f"{path}: unexpected {group} case count")
        for i, record in enumerate(records, 1):
            files[PurePosixPath(f"{group}-{i:02}.in")] = record["in"].encode("ascii")
            files[PurePosixPath(f"{group}-{i:02}.ans")] = record["out"].encode("ascii")
    return files


def verify(name, files, expected_count, temporary, tolerance=0, relative=0,
           label="published contest cases", *, bundled=False):
    inputs = {path: content for path, content in files.items() if path.suffix == ".in"}
    if len(inputs) != expected_count:
        raise ValueError(f"{name}: expected {expected_count} inputs, found {len(inputs)}")
    driver = temporary / f"{name}.cpp"
    adapter = ROOT / "examples/judges" / f"{name}.cpp"
    flags = []
    if bundled:
        driver.write_text(bundle([], adapter), encoding="utf-8")
    else:
        driver.write_text(adapter_lines(adapter), encoding="utf-8")
        flags = ["-include", str(temporary / "printed.hpp")]
    binary = temporary / name
    subprocess.run([
        os.environ.get("CXX", "c++"), "-std=c++17", "-O2", "-DNDEBUG",
        *flags, str(driver), "-o", str(binary),
    ], check=True)
    for path, data in sorted(inputs.items()):
        actual = subprocess.run([str(binary)], input=data, capture_output=True,
                                check=True, timeout=10).stdout.split()
        expected = files[path.with_suffix(".ans")].split()
        if len(actual) != len(expected):
            raise ValueError(f"{name}/{path.name}: incorrect output length")
        for index, (x, y) in enumerate(zip(actual, expected)):
            if tolerance == 0 or (name == "road_times" and index % 4 < 2):
                matches = x == y
            else:
                matches = math.isclose(float(x), float(y), rel_tol=relative, abs_tol=tolerance)
            if not matches:
                raise ValueError(f"{name}/{path.name}: token {index + 1}: {x!r} != {y!r}")
    count = len(inputs)
    if name == "omnicircumnavigation":
        count = sum(int(content.split(None, 1)[0]) for content in inputs.values())
    if name in ("aoj_spherical_distance", "aoj_most_distant_point", "aoj_segment_distance"):
        count = sum(len(content.split()) for path, content in files.items() if path.suffix == ".ans")
    print(f"{name}: {count} {label} passed", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("cache", type=Path, help="directory for checksum-pinned judge archives")
    parser.add_argument("--bundled-only", action="store_true", help="run published cases on bundled AOJ adapters")
    args = parser.parse_args()
    args.cache.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="cp-contest-judge-") as build:
        temporary = Path(build)
        if args.bundled_only:
            submissions = load()["submissions"]
            for name, (problem, count, digest) in BUNDLED_AOJ.items():
                if not submissions[name].get("contest_data"):
                    raise ValueError(f"{name}: missing contest-data evidence in the catalog")
                verify(name, aoj_files(args.cache, problem, count, digest), count, temporary,
                       label="official AOJ cases", bundled=True)
            return
        (temporary / "printed.hpp").write_text(render_source(read_profile(GEOMETRY_PROFILE)), encoding="utf-8")
        verify("omnicircumnavigation", omnicircumnavigation_files(args.cache), 2, temporary)
        verify("road_times", dict(road_files(archive(args.cache, ROAD))), 54, temporary, 1e-6, 1e-6)
        verify("cheese_if_you_please", dict(zip_judge_files(archive(args.cache, CHEESE), "cheeseifyouplease")), 32, temporary, 0.001)
        verify("polycut_total_volume", polycut_total_volume_files(args.cache), 13, temporary)
        verify("codeforces_polygon_balance", codecontests_files("codeforces_polygon_balance", (2, 3, 55)), 60, temporary,
               1e-4, 1e-4, label="published CodeContests cases")
        verify("codeforces_mogohu_rea", codecontests_files("codeforces_mogohu_rea", (1, 4, 38)), 43, temporary,
               label="published CodeContests cases")
        verify("abstract_art", dict(zip_judge_files(archive(args.cache, ABSTRACT_ART), "abstractart")),
               22, temporary, 1e-6, 1e-6)
        for name, problem, count, digest, tolerance in (
            ("aoj_segment_distance", "CGL_2_D", 20,
             "d45a4e9ec1ef39c8cc8e3620f0638bc0dcf4c0792818d906c01f3a93c6a8598b", 1e-6),
            ("aoj_most_distant_point", "1283", 1,
             "ccc06a3d4ca63e17e2e4c225a278e3336f0d6e878a78a99a1694a3202f74a184", 1e-5),
            ("aoj_spherical_distance", "0177", 1,
             "6791e4eda89291dad0f0571bb83e6c78029717c5d4abc6a6a79493cc8320748c", 0),
            ("aoj_convex_polygon_queries", "CGL_3_C", 20,
             "454149b898ab9f6ea57231078cf88f3b83aac0c33255d64ba1bfe4c451dde832", 0),
            ("aoj_line_hull_intersection", "CGL_4_C", 16,
             "95d9630fb40a9c54bcedd746bd159b2d6a1aa1752d4c50d31ccb806ed83ac88a", 1e-5),
            ("aoj_convex_polygon_clipping", "CGL_4_C", 16,
             "95d9630fb40a9c54bcedd746bd159b2d6a1aa1752d4c50d31ccb806ed83ac88a", 1e-6),
            ("aoj_triangle_incircle", "CGL_7_B", 32,
             "2a833249c67cc06880273419ff52890212298efe4b271da3e3dbfda7fc1a406f", 1e-6),
            ("aoj_circle_overlap_area", "CGL_7_I", 40,
             "e3872febde2111ddea420b3a49f7a9f986e68fe79cf052bff0bcfb040f1d7f41", 1e-6),
            ("aoj_circumcircle", "CGL_7_C", 32,
             "7865be7b9c04f734e36e2d322ddbc5dae663ea7ad4313e28d05cc86a0d3ad271", 1e-6),
            ("aoj_line_circle_intersection", "CGL_7_D", 12,
             "e2361d93c371fbeadf6e6e4bdfe10cbc24ff1186f92386354c19aa36b741c284", 1e-6),
            ("aoj_circle_intersection", "CGL_7_E", 25,
             "fb6d1af142cd7074f6e1ff5df2deeb0a2f5cb094b0e766c0a32335fa76542c34", 1e-6),
            ("aoj_point_circle_tangents", "CGL_7_F", 20,
             "a771cc932e65b33689afab127b60e4698be2d128e6706a4a77211038d22c804d", 1e-5),
            ("aoj_common_circle_tangents", "CGL_7_G", 40,
             "c74e948637819e1ff660e253cabe49e78132019584bce563479426d3f5cffc10", 1e-5),
            ("aoj_circle_polygon_area", "CGL_7_H", 32,
             "5a9100d4d3217a3b3ad428af1625abd9b8a50855c4664ed63a3d4a3f13b771e9", 1e-5),
        ):
            verify(name, aoj_files(args.cache, problem, count, digest), count, temporary, tolerance)


if __name__ == "__main__":
    main()
