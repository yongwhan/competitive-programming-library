# Releases and verification

Take the ZIP, booklet, or exact printed source from the [latest GitHub release](https://github.com/yongwhan/competitive-programming-library/releases/latest). For a specific commit, download the corresponding artifacts from [Verify library](https://github.com/yongwhan/competitive-programming-library/actions/workflows/verify.yml).

| Asset | Use |
| --- | --- |
| `cp-library-vVERSION.zip` | C++17 headers, complete standalone submissions, offline codebook, CLI, VS Code snippets, and CMake install files |
| `icpc-reference-a4.pdf`, `icpc-reference-letter.pdf` | General team booklet with page index and shared preamble |
| `icpc-geometry-a4.pdf`, `icpc-geometry-letter.pdf` | Optional geometry and numerical booklet |
| `icpc-reference-source.hpp`, `icpc-geometry-source.hpp` | Exact C++ printed in each booklet. Older releases call the general source `icpc-source.hpp`. |
| `SHA256SUMS` | Digests for the files distributed together |

For a text-based alternative to a tagged release's PDF booklets, open the matching `.hpp` assets from that same release in a text editor, or open `codebook.html` from the release ZIP. The [booklet guide](codebook.md#compact-icpc-booklet) describes the hosted equivalents.

Start by compiling the connectivity example from the extracted ZIP or a fresh checkout.

```sh
c++ -std=c++17 -Iinclude examples/dynamic_connectivity.cpp -o /tmp/cp-connectivity
/tmp/cp-connectivity
CXX=c++ bash tests/run.sh --header data-structures/static_range_minimum.hpp
```

The example prints `true` and then `false`. The focused check compiles one public header on its own, runs its regression translation units and guide example, and verifies its bundled adapters. Run `bash tests/run.sh` without arguments for the full local suite. See [CMake installation](cmake.md) for version selection and [compiler support](cmake.md#compiler-support) for the portable bundle.

## Verify the CSES distribution

The hosted and offline codebooks show the source commit beside the CSES task count.
The ZIP carries the same commit in `BUILD_COMMIT.txt`. Before publishing, CI verifies
that both codebooks link and index all 400 audited IDs, and that the ZIP catalogs and
ships the corresponding standalone adapters and primary fixtures for the verified commit.
CI also compares every hosted source and primary fixture download against the checked ZIP.

```sh
mkdir -p /tmp/cp-site/downloads
python3 tools/package.py /tmp/cp-site/downloads/cp-library.zip
python3 tools/codebook.py --downloads --verified-zip /tmp/cp-site/downloads/cp-library.zip /tmp/cp-site/index.html
python3 tests/check_cses_release.py /tmp/cp-site/index.html /tmp/cp-site/downloads/cp-library.zip \
  --commit "$(git rev-parse HEAD)" --check-downloads
```

## Verify a live tagged release

GitHub Actions checks for a released tag after deploying the codebook. Publishing a release also launches the same verifier, so the check runs when either the codebook or the release becomes available first. The verifier resolves the tag, checks both live commit markers and the ZIP's embedded identity, then downloads the ZIP, four PDFs, and two printed C++ listings from both services. It compares their bytes and checks both SHA-256 manifests. A Pages build without a matching published release skips the release comparison.

Compare a release while Pages serves its tagged commit. Check the first line of [build.txt](https://yongwhan.github.io/competitive-programming-library/downloads/build.txt) against the release tag’s commit. Supply the matching tag in the [Verify live codebook release workflow](https://github.com/yongwhan/competitive-programming-library/actions/workflows/verify-live-release.yml) or set `tag` to that release tag and run the same check locally.

```sh
python3 tests/check_live_release.py "$tag"
```

The check waits briefly for GitHub Pages after a deployment and allows up to 20 minutes when a release is published. Once the expected commit is live, missing or mismatched assets fail the check. For a failed check, open its job log to identify the missing or mismatched file, then compare the release's verification run with the live build link.

After Pages advances, verify a tagged download using the `SHA256SUMS` from that same release. Save all seven assets and the manifest in one directory, then run `shasum -a 256 -c SHA256SUMS` there.

## Build version-matched assets

Use a checkout whose `VERSION` agrees with the intended tag. The generated ZIP stores that metadata as `VERSION.txt` to avoid a collision with the C++ standard header `<version>` on case-insensitive filesystems. From that checkout, install the ReportLab version used by the verified print workflow and stage the artifacts. The current documented renderer is 4.4.10. See the [print-reference job](https://github.com/yongwhan/competitive-programming-library/actions/workflows/verify.yml) for the distro package and Poppler versions used in CI.

```sh
python3 -m pip install reportlab==4.4.10
python3 tools/release_bundle.py /tmp/cp-release
(cd /tmp/cp-release && shasum -a 256 -c SHA256SUMS)
```

Use a new output directory for each build. The compiler and checker jobs validate the [catalog’s evidence](verification.md), and the print jobs compile the exact exported listings. The stage command creates local assets for review. When updating the renderer, rebuild both profiles in both paper sizes and run the print checks. Compare the exported C++ and PDF pagination against the previous build, then update the documented version. Publishing uses the repository's normal release workflow.
