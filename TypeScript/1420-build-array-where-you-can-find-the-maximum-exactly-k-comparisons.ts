// Time: O(n * m * k)
// Space: O(m * k)
// Topic: Dynamic Programming, Prefix Sum, Combinatorics
function numOfArrays(n: number, m: number, k: number): number {
  const MOD = 1_000_000_007;
  if (k === 0) return 0;
  // ways[cost][max] counts arrays of the current length by search cost and maximum.
  let ways = Array.from({ length: k + 1 }, () => new Array<number>(m + 1).fill(0));
  ways[0][0] = 1;
  for (let length = 1; length <= n; length++) {
    const next = Array.from({ length: k + 1 }, () => new Array<number>(m + 1).fill(0));
    for (let cost = 1; cost <= k; cost++) {
      let smaller = ways[cost - 1][0];
      for (let max = 1; max <= m; max++) {
        // Either one of max values that keep the maximum, or max itself after a smaller maximum.
        next[cost][max] = (ways[cost][max] * max + smaller) % MOD;
        smaller = (smaller + ways[cost - 1][max]) % MOD;
      }
    }
    ways = next;
  }
  return ways[k].reduce((a, b) => (a + b) % MOD, 0);
}
