# String search and indexing

Move from locating one pattern to comparing prefixes and finally indexing the whole string.

**Prerequisite check.** Find the two occurrences of aba in ababa and explain why a nonoverlapping search misses one.

## 1. Apply — String Matching

**Submission** [`string_matching`](../verification.md#string-matching)

<details>
<summary>Worked solution</summary>

Run [KMP](../reference/strings/pattern_matching.md) with pattern `aba` on text `ababa`. The first match ends at index 2. Its suffix `a` is also a prefix of the pattern, so the next two letters complete a second match at index 4. After a mismatch or a full match, the prefix function preserves the longest suffix that can start the next match, which handles overlaps.

The matcher takes `O(n + m)` time for a text of length `n` and pattern of length `m`. The submission counts the returned positions. A pattern longer than the text yields zero.

</details>

## 2. Choose — Z Algorithm

**Submission** [`zalgorithm`](../verification.md#zalgorithm)

<details>
<summary>Worked solution</summary>

For the match length against the prefix at every starting position, use the Z-function from the same header. For `ababa`, the judge expects `[5, 0, 3, 0, 1]`. Inside the current rightmost prefix-match window, a shifted earlier Z-value tells how much already matches. If it reaches the right edge, extend explicitly. Comparisons past that edge can advance it only `n` times.

The algorithm takes `O(n)` time and space. Check the convention at index zero. The judge counts the full string there.

</details>

## 3. Combine — Number of Substrings

**Submission** [`number_of_substrings`](../verification.md#number-of-substrings)

<details>
<summary>Worked solution</summary>

A substring is a prefix of some suffix. Build the [suffix array and adjacent LCPs](../reference/strings/suffix_array.md). For `banana`, the suffixes in order are `a, ana, anana, banana, na, nana`. They have 21 prefixes in total and adjacent LCP lengths `1, 3, 0, 0, 2`, leaving 15 distinct substrings. Prefixes of a fixed string form a contiguous block in suffix order, so every prefix already seen in an earlier suffix is shared with the immediate predecessor.

The doubling-based suffix sort takes `O(n log(n+1))` and the LCP scan takes `O(n)`. Use a 64-bit count. An all-equal string contributes just one distinct substring of each length.

</details>

### Transfer exercise

**Attempt.** A fixed text has up to 100,000 characters and the pattern queries have total length up to 500,000. Return the earliest one-based starting position of every query pattern. Choose the index and give a proof that its first matching entry in the index need not be the earliest text position. [CSES Pattern Positions](https://cses.fi/problemset/task/2104/)

<details>
<summary>Score your solution out of 3</summary>

- **1 point for the choice.** Use the suffix array to find the contiguous prefix-match interval with two binary searches. Query the minimum original starting position over that interval. [Suffix array](../reference/strings/suffix_array.md) · [Sparse table](../reference/data-structures/sparse_table.md)
- **1 point for the constraints.** Preprocess in `O(n log(n+1))` time and space with a sparse table. A pattern of length (m) costs `O(m log(n+1))` for interval searches and constant time for the minimum. Handle missing intervals and add one only to valid positions.
- **1 point for the proof.** Prefix matches form one lexicographic interval. The suffix order depends on characters after the matching prefix, while the requested minimum depends on original text offsets.

</details>

### Transfer to another judge

**Attempt.** For each appended byte from the input alphabet, determine what can change about the set of substrings. Try a repeated-character string. [Palindromes and Super Abilities](https://acm.timus.ru/problem.aspx?num=1960&space=1)

<details>
<summary>Model solution and verification</summary>

At each append, only the longest palindromic suffix can be new. Every shorter palindromic suffix of that palindrome also occurs as its prefix. Insert nodes for new distinct palindromes and count them after each append. [Checked adapter](../verification.md#timus-palindromes)

</details>

### Advanced transfer

**Attempt.** Count overlaps in a repeated string such as `AAAA`. Decide how a match of a longer prefix contributes to a shorter prefix. [Prefixes and Suffixes](https://codeforces.com/problemset/problem/432/D)

<details>
<summary>Model solution and verification</summary>

Give each prefix one count for its occurrence at the start of the text. Process prefix lengths from longest to shortest and add each count to its longest proper border. At any given end position, this chain visits every prefix that ends there exactly once. Follow the chain from the entire string to select just the borders, then print those lengths in ascending order. Both passes are linear. [Checked adapter](../verification.md#codeforces-prefixes-and-suffixes)

</details>
