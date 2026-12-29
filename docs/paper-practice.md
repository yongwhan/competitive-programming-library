# Practice with the printed ICPC reference

Use one printed copy, an empty editor buffer, and a clock. Pick the same A4 or US Letter layout your team plans to use. Each dependency note gives both a listing title and its start page. The page index also links to the listings in the PDF. [Get the booklets](https://yongwhan.github.io/competitive-programming-library/)

## Find, type, and check

1. Choose a task and open its judge statement. Start the clock and locate the listings in the booklet. Write down the page numbers and the limits that matter for the task.
2. Run `plan` after your lookup to compare your list with the listings the driver needs. Type the shared preamble, the dependency listings in order, and the selected code. Close `namespace cp` at the end. Save the transcript as `typed.cpp`. The tool supplies the judge adapter's `main()`.
3. Run `check`. Record how long lookup, transcription, and repairs took. If it fails, locate the mismatch in the paper listing before opening the exported source.
4. For a second attempt, read the judge statement again and write your own driver. Submit it to the judge or replay the official generators with an upstream checkout.

```sh
python3 tools/paper_drill.py list
python3 tools/paper_drill.py plan lca
python3 tools/paper_drill.py check lca typed.cpp
```

Each drill runs offline with a C++17 compiler. The School Dance drill runs a semantic checker that accepts any maximum matching. Other drills compare the catalog fixtures. Add `--sanitize` for a debug build on a compiler with the sanitizer runtimes. For a Library Checker drill, use `--upstream /path/to/library-checker-problems` for official generated cases and the checker from that checkout. [Set up Library Checker](practice.md)

| Drill | What to watch while typing |
| --- | --- |
| `unionfind` | Negative root links store component sizes |
| `point_add_range_sum` | Half-open prefix sums, loop increments, 64-bit accumulation |
| `staticrmq` | Right block starts at the end index minus the block length |
| `lca` | Type the sparse table before LCA. Include a same-vertex query in a manual check. |
| `shortest_path` | Handle unreachable outcomes and reverse the recovered path |
| `cses_school_dance` | Separate left and right index ranges and skip unmatched mates |
| `minimum_enclosing_circle` | Use the geometry booklet's exact boundary predicate and check coincident points |

## Team rehearsal

Give the printed copy to one teammate and the keyboard to another. The reader calls out the contract and dependencies. The typist reads back index ranges and sentinel values before compiling. Switch roles for the next drill.

| Task and edition | Find time | Type time | Fix time | First failure | Final verdict |
| --- | ---: | ---: | ---: | --- | --- |
| | | | | | |

Keep old attempts. Compare the same task, booklet edition, and roles before judging an improvement. Log lookup problems by missing index terms or dependency navigation. Log transcription problems by the skipped line, changed token, or unsupported assumption that caused them. [Printed reference and source](codebook.md)
