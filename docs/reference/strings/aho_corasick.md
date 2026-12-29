# Aho–Corasick

[Header source](../../../include/strings/aho_corasick.hpp) · [All reference guides](../../headers.md)

Search many lowercase patterns in one pass over the text.

## API

- Insert each nonempty pattern with `add(pattern)` and save the returned terminal state. State 0 is the empty prefix. Duplicate insertions return the same state.
- Call `build()` after all insertions. Then `advance(state, symbol)` consumes one character, and `count_occurrences(text)` returns one count per trie prefix. Read a pattern’s count using its terminal state.
- `size()` counts trie states including the root. `parent(state)` and `failure(state)` expose trie and failure links. Both links of the root point to 0.

## Correctness sketch

### When to choose it

Choose Aho–Corasick for one text scan with many fixed patterns over a suitable alphabet. If you only need one pattern, KMP avoids the trie. Use global occurrence counts for per-pattern totals and enumerate matching ends when a subsequent DP needs positions.

After reading a character, the automaton state is the longest suffix of the text so far that is a trie prefix. A missing transition follows the current state’s failure link to a shorter candidate. Breadth-first construction lets it reuse transitions from shallower states. Every other matching suffix lies on the resulting state’s failure chain. Tallying visited states and propagating counts backward along failure links therefore counts every occurrence exactly once for each prefix.

### Worked proof

Let the active trie state represent the longest suffix of the scanned text that is also a dictionary prefix. When a direct edge on c is missing, any valid shorter suffix after reading c must come from a proper suffix of the old state followed by c. Failure links enumerate exactly those suffixes in decreasing length. The first available transition gives the new longest one. Breadth-first construction makes every shorter transition available before a longer state needs it.

At a text boundary, every dictionary word ending there is either the active state or a terminal on its failure chain. For a decomposition count, a terminal of length L gives a predecessor at boundary i−L. Each decomposition of the prefix ending at i chooses one last word and one decomposition of that predecessor, proving the transition. For total counts without positions, count scanned states and propagate visits in reverse failure-link BFS order to add each state's visits to all suffix states.

### Counterexample

With patterns abx and b, scanning ab ends at the nonterminal trie prefix ab. Reading only the active state's terminal flag misses the match b from the failure link. With dictionary {a,ba,aba}, the prefix aba has two decompositions, so choosing only the longest terminal would also miss a+ba.

## Runnable example

Find overlapping occurrences of `aba`, `ba`, and `a` in `ababa`. At the final character the automaton is in state `aba`, whose failure chain also accounts for `ba` and `a`.

```cpp
#include <iostream>

#include "strings/aho_corasick.hpp"

int main() {
    cp::AhoCorasick patterns;
    const auto aba = patterns.add("aba");
    const auto ba = patterns.add("ba");
    const auto a = patterns.add("a");
    patterns.build();
    const auto count = patterns.count_occurrences("ababa");
    std::cout << count[aba] << ' ' << count[ba] << ' ' << count[a] << '\n';
}
```

```text
2 2 3
```

## Contest edge cases

- With `S` trie states, the dense table uses `O(26S)` space and builds in `O(26S)` after inserting the patterns. Counting takes `O(text length + S)`. Account for the dense table when the input approaches a million states.
- Patterns and text use characters `a` through `z`. Start a streaming scan at state 0 and keep the state across chunks if a match may span a boundary.
- State 0’s count is the number of boundaries in the text. Overlaps count as separate matches. [Judge adapter](../../../examples/library-checker/aho_corasick.cpp)

### Checked exercise

Use [Word Combinations](../../verification.md#cses-word-combinations). Try text aaa with dictionary {a,aa}. Predict 3 decompositions and identify the two possible last words at each boundary.
