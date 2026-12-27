# String search and indexing

Move from locating one pattern to comparing prefixes and finally indexing the whole string.

## 1. Apply — String Matching

**Submission** [`string_matching`](../verification.md#string-matching)

**Worked solution.** Run [KMP](../reference/strings/pattern_matching.md) with pattern `aba` on text `ababa`. The first match ends at index 2. Its suffix `a` is also a prefix of the pattern, so the next two letters complete a second match at index 4. After a mismatch or a full match, the prefix function preserves the longest suffix that can start the next match, which handles overlaps.

The matcher takes `O(n + m)` time for a text of length `n` and pattern of length `m`. The submission counts the returned positions. A pattern longer than the text yields zero.

## 2. Choose — Z Algorithm

**Submission** [`zalgorithm`](../verification.md#zalgorithm)

**Worked solution.** For the match length against the prefix at every starting position, use the Z-function from the same header. For `ababa`, the judge expects `[5, 0, 3, 0, 1]`. Inside the current rightmost prefix-match window, a shifted earlier Z-value tells how much already matches. If it reaches the right edge, extend explicitly. Comparisons past that edge can advance it only `n` times.

The algorithm takes `O(n)` time and space. Check the convention at index zero. The judge counts the full string there.

## 3. Combine — Number of Substrings

**Submission** [`number_of_substrings`](../verification.md#number-of-substrings)

**Worked solution.** A substring is a prefix of some suffix. Build the [suffix array and adjacent LCPs](../reference/strings/suffix_array.md). For `banana`, the suffixes in order are `a, ana, anana, banana, na, nana`. They have 21 prefixes in total and adjacent LCP lengths `1, 3, 0, 0, 2`, leaving 15 distinct substrings. Prefixes of a fixed string form a contiguous block in suffix order, so every prefix already seen in an earlier suffix is shared with the immediate predecessor.

The doubling-based suffix sort takes `O(n log(n+1))` and the LCP scan takes `O(n)`. Use a 64-bit count. An all-equal string contributes just one distinct substring of each length.
