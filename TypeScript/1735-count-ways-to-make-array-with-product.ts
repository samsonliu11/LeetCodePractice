// Time: O(log k) per query after O(V log V) preparation for values up to V = 10^4
// Space: O(V)
// Topic: Math, Combinatorics, Number Theory
function waysToFillArray(queries: number[][]): number[] {
  const MOD = 1_000_000_007;
  const limit = 10_000;
  const smallest = new Int32Array(limit + 1);
  for (let prime = 2; prime <= limit; prime++) {
    if (smallest[prime] > 0) continue;
    for (let multiple = prime; multiple <= limit; multiple += prime) smallest[multiple] ||= prime;
  }
  // spread[e][n] = C(n + e, e) distributes e copies of a prime over n + 1 places. By Pascal's rule
  // no inverses are needed, and values up to 10^4 have at most 13 prime factors.
  const spread = [new Int32Array(limit).fill(1)];
  for (let copies = 1; copies <= 13; copies++) {
    const row = new Int32Array(limit).fill(1);
    for (let n = 1; n < limit; n++) row[n] = (row[n - 1] + spread[copies - 1][n]) % MOD;
    spread.push(row);
  }

  return queries.map(([n, k]) => {
    let ways = 1;
    // Different primes are distributed independently.
    while (k > 1) {
      const prime = smallest[k];
      let copies = 0;
      for (; k % prime === 0; k /= prime) copies++;
      const factor = spread[copies][n - 1];
      // Splitting the factor keeps every intermediate product below 2^53.
      ways = (((ways * (factor >>> 16)) % MOD) * 65536 + ways * (factor & 65535)) % MOD;
    }
    return ways;
  });
}
