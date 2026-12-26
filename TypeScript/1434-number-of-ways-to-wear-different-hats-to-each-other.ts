// Time: O(H * n * 2^n) for H hat types
// Space: O(2^n)
// Topic: Dynamic Programming, Bitmask, Combinatorics
function numberWays(hats: number[][]): number {
  const MOD = 1_000_000_007;
  const wearers = Array.from({ length: 41 }, (): number[] => []);
  hats.forEach((liked, person) => liked.forEach((hat) => wearers[hat].push(1 << person)));

  // ways[mask] dresses exactly the people of mask with the hats considered so far.
  const ways = new Array<number>(1 << hats.length).fill(0);
  ways[0] = 1;
  for (const people of wearers) {
    // Descending order uses every hat at most once.
    for (let mask = ways.length - 1; mask > 0; mask--) {
      for (const person of people) if (mask & person) ways[mask] = (ways[mask] + ways[mask ^ person]) % MOD;
    }
  }
  return ways[ways.length - 1];
}
