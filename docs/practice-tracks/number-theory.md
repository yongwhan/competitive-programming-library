# Divisors and modular binomial coefficients

[All tracks](../practice-tracks.md) · [Choose an algorithm](../choose.md)

Choose preprocessing from the query count and the largest input.

**Prerequisite check.** Factor 72 and derive its number of divisors by choosing one exponent independently per prime.

## 1. Apply — Counting divisors

**Submission** [`cses_counting_divisors`](../verification.md#cses-counting-divisors)

<details>
<summary>Worked solution</summary>

Build a [smallest-prime-factor table](../reference/mathematics/prime_sieve.md) through the largest queried value. For 72, repeated divisions give `2^3 · 3^2`. Choose the exponent of 2 in four ways and the exponent of 3 in three ways for 12 divisors. For 1, the product over an empty set of primes is one.

</details>

## 2. Choose — Exact combinations

**Submission** [`combinations`](../verification.md#combinations)

<details>
<summary>Worked solution</summary>

For an exact count such as `C(10,3) = 120`, [cancel factors before multiplying](../reference/mathematics/binomial.md) so intermediate products fit whenever the result does. The exact helper reports overflow if the final result does not fit.

</details>

## 3. Combine — Binomial coefficient modulo a prime

**Submission** [`binomial_coefficient_prime_mod`](../verification.md#binomial-coefficient-prime-mod)

<details>
<summary>Worked solution</summary>

All queries in the judge input share one prime and have `n` below it. Precompute factorials and inverse factorials through the largest `n`. Each query then uses one product of three table entries modulo the prime. [Prime binomial coefficients](../reference/mathematics/prime_binomial.md) also covers larger `n` via Lucas’s theorem when the table covers every base-prime digit.

</details>

### Transfer exercise

**Attempt.** You have many queries x ≤ 10^6. For each, return the number of divisors of x that are divisible by p^k, including the case p does not divide x.

<details>
<summary>Model solution</summary>

Factor x with a smallest-prime table. If exponent e of p is below k, the count is zero. Otherwise choose e-k+1 permissible exponents of p and multiply by each other factor's exponent count. For k=0, every divisor is counted.

</details>
