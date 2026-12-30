# SPDX-License-Identifier: MIT
"""Build representative CMake clients from source and from a relocated install."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory


def build_and_test(source, build_dir, option):
    subprocess.run(["cmake", "-S", str(source), "-B", str(build_dir),
                    "-DCMAKE_BUILD_TYPE=Release", *option], check=True)
    subprocess.run(["cmake", "--build", str(build_dir), "--config", "Release"], check=True)
    subprocess.run(["ctest", "-C", "Release", "--output-on-failure"], cwd=build_dir, check=True)


def main():
    root = Path(__file__).resolve().parents[1]
    clients = root / "tests/cmake"
    version_file = root / "VERSION"
    if not version_file.is_file():
        version_file = root / "VERSION.txt"
    version = version_file.read_text(encoding="ascii").strip()
    with TemporaryDirectory(prefix="cp-cmake-") as temporary:
        scratch = Path(temporary)
        checkout = scratch / "source"
        installed, relocated = scratch / "install", scratch / "relocated package"
        build_and_test(clients, checkout, [f"-DCP_SOURCE_DIR={root}"])
        subprocess.run(["cmake", "--install", str(checkout), "--config", "Release",
                        "--prefix", str(installed)], check=True)
        installed.rename(relocated)
        build_and_test(clients, scratch / "consumer", [
            f"-DCMAKE_PREFIX_PATH={relocated}", f"-DCP_EXPECTED_VERSION={version}"
        ])


if __name__ == "__main__":
    main()
