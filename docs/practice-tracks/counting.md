# Counting and convolution

Start with one combinatorial count, then compute a whole sequence of counts indexed by a sum.

**Prerequisite check.** Multiply (1 + 2x) and (1 + 3x) and interpret the coefficient of x as two choices.

## 1. Apply — Combinations

**Submission** [`combinations`](../verification.md#combinations)

<details>
<summary>Worked solution</summary>

To count ways to choose two of five items, compute `5 × 4 / (2 × 1) = 10`. The numerator orders the chosen items, and each unordered pair contributes two such orderings. The [binomial helper](../reference/mathematics/binomial.md) uses symmetry to take the smaller of `k` and `n-k`, then multiplies a factor at a time with cancellation to avoid avoidable overflow.

It takes `O(min(k, n-k))` iterations of fixed-width arithmetic and gcd. Handle the judge’s `0 0` terminator separately. Choosing zero items from a positive number of items gives one way.

</details>

## 2. Choose — AtCoder ATC001 C

**Submission** [`fft_polynomial_product`](../verification.md#fft-polynomial-product)

<details>
<summary>Worked solution</summary>

Represent each menu as a vector indexed by price. If main dish counts at prices 1 and 2 are `[2, 1]` and side dish counts are `[1, 3]`, their pair counts at prices 2, 3, and 4 are `[2, 7, 3]`. The price-3 count is `2 × 3 + 1 × 1`. Each term in the convolution corresponds to one split of the total price, so an [FFT](../reference/numerical-algorithms/convolution.md) computes all prices together.

Time is `O(L log L)` and space is `O(L)` for padded length `L`. Use coefficient zero equal to zero for the menu polynomial. Round final coefficients for this bounded integer task.

</details>

## 3. Combine — Convolution Mod 1,000,000,007

**Submission** [`convolution_mod_1000000007`](../verification.md#convolution-mod-1000000007)

<details>
<summary>Worked solution</summary>

Use the same coefficient-product identity with [exact modular convolution](../reference/numerical-algorithms/modular_convolution.md). For `[1000000006, 2]` times `[3, 4]`, the coefficients reduce to `[1000000004, 2, 8]`. For large inputs the helper transforms under three NTT-friendly primes, multiplies pointwise, and combines each coefficient’s residues by the Chinese remainder theorem. The coefficient bound is below the product of those primes, so the recovered integer has a unique requested residue.

For large inputs time is `O(L log L)` and space is `O(L)` for padded length `L`. Check the supported transform length. Normalize input coefficients when adapting the solution to problems with negative values.

</details>

### Transfer exercise

**Attempt.** Two independent groups contribute nonnegative scores at most 100,000 each. Given counts for individual scores, report the number of combined outcomes for every total modulo 998244353.

<details>
<summary>Model solution</summary>

Treat the two count arrays as coefficient vectors and convolve them with an NTT. Each coefficient sums all score splits. The result has length up to 200,001, and a transform of length 262,144 suffices. The identity pair at score zero is handled by the constant coefficient.

</details>

### Transfer to another judge

**Attempt.** Determine which output coefficients can change if one high-degree input coefficient becomes zero. [AtCoder FFT](https://atcoder.jp/contests/atc001/tasks/fft_c)

<details>
<summary>Model solution and verification</summary>

Each pair of input degrees contributes to just their sum. Put both arrays in increasing degree order, including the zero constant coefficients implied by the task. Pad to cover the full product before transforming. Test sparse inputs with just one nonzero term on each side so the expected degree and value are known. This adapter uses floating-point FFT and rounds the recovered coefficients to the nearest integer. The small nonnegative coefficients and task bounds make rounding practical. Use exact modular convolution if larger coefficients make precision the limiting factor. [Checked adapter](../verification.md#fft-polynomial-product)

</details>
