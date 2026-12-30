# Source notes

The [per-file audit](legacy-audit.md) records the first visible repository commit, attribution evidence, GNU syntax results, and related maintained APIs for each historical file.

## Evidence and reuse terms

| Compared source | What the audit established | Reuse evidence |
| --- | --- | --- |
| [CP4 source at b224316](https://github.com/stevenhalim/cpbook-code/tree/b22431664e67a618660f16c394694a983751ffab) | Book examples have overlapping routines, chapters, examples, and problem IDs. Several versions differ materially. | The [CP4 README](https://github.com/stevenhalim/cpbook-code/blob/b22431664e67a618660f16c394694a983751ffab/README.md) allows copying, adapting and using the code in that repository, requests credit, and mentions the UPL. The exact older editions and the parts derived from them remain unresolved. |
| [Jongman Koo’s book archive](https://book.algospot.com/src.html) | Compared the public `algosrc.zip` archive, SHA-256 `d50459e0c35cc3dc201e8c7277da0c862714b9fa96bf6cb5b34a856801248e20`. | The download page carries a copyright notice. The inspected download and page did not establish redistribution terms for the snippets. |
| [CP-Algorithms at 00b7b3f](https://github.com/cp-algorithms/cp-algorithms/tree/00b7b3fa52cb701bb03fdd29aeee89e19139d55a) | Compared named code blocks in the published article sources. Several matches extend beyond the original Dinic attribution. | The compared snapshot carries [CC BY-SA 4.0 terms](https://github.com/cp-algorithms/cp-algorithms/blob/00b7b3fa52cb701bb03fdd29aeee89e19139d55a/LICENSE). Review the source revision and applicable attribution and share-alike terms per adaptation. |
| [Tourist’s flow template](https://github.com/the-tourist/algo/blob/27958d4a249b07f433cba601a4eee4d877f4caf1/flows/mcmf.cpp) | The flow core matches the archived min-cost-flow snippet. | The compared repository did not identify a reuse license. The commented submission supplies a source lead. |
| [Point in Polygon submission](https://github.com/meysamaghighi/Kattis/blob/6282fdde5807ced4a2219e77d283d63cd85d0438/Point%20in%20Polygon/a.cpp) | The in-file credit resolves to a source with matching geometry routines. | The compared repository did not identify a reuse license. |
| [BigInt fork](https://gist.github.com/syntaxhacker/e3e65ed1e61a06d8ad620cf6dba7d938#file-bigint-cpp) | Near-complete overlap points to a shared implementation. | The gist is itself a fork. Original authorship and reuse terms remain unresolved. |

The MIT distribution is built from maintained sources by [the packaging tool](../tools/package.py). Historical files retain their in-file credit and individual terms. Source matching used file headers, commit history and token comparisons with the snapshots above, followed by inspection of the strongest candidate matches. Common formulas, generic algorithm names and import commits alone were treated as weak evidence.

## Review a historical file

Run `python3 tools/check_legacy_inventory.py --reuse-report` to export the audit as JSON. Each row gives the first visible commit, source evidence, any upstream leads, related maintained headers, GNU syntax status, and distribution scope. A matching algorithm or source lead does not establish reuse terms. Give preference to the independently maintained replacement when one exists. To import an adaptation, record the exact upstream file and revision and verify its applicable terms and attribution first.

The ZIP packager rejects archived paths and checks the license identifier on every maintained source input it distributes. Generated bundles are built from those inputs. Historical code with unresolved origin or terms stays in the archive, with its source leads in the inventory.
