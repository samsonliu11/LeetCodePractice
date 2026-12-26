// Time: O(n^2)
// Space: O(n)
// Topic: Dynamic Programming, Prefix Sum, Combinatorics
function numPermsDISequence(s: string): number {
  const MOD = 1_000_000_007;
  // ways[r] counts arrangements of the values so far whose last value has rank r among them.
  let ways = [1];
  for (const c of s) {
    const count = ways.length;
    const next = new Array<number>(count + 1).fill(0);
    if (c === "I") {
      for (let rank = 1; rank <= count; rank++) next[rank] = (next[rank - 1] + ways[rank - 1]) % MOD;
    } else {
      for (let rank = count - 1; rank >= 0; rank--) next[rank] = (next[rank + 1] + ways[rank]) % MOD;
    }
    ways = next;
  }
  return ways.reduce((sum, count) => (sum + count) % MOD, 0);
}
