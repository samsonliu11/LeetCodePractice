// Time: O(n^3 / k)
// Space: O(n^2)
// Topic: Dynamic Programming, Interval DP, Prefix Sum
function mergeStones(stones: number[], k: number): number {
  const n = stones.length;
  if ((n - 1) % (k - 1) !== 0) return -1;
  const prefix = [0];
  for (const stone of stones) prefix.push(prefix[prefix.length - 1] + stone);

  // cost[i][j] merges piles i..j as far as their number allows, which leaves (j - i) % (k - 1) + 1.
  const cost = Array.from({ length: n }, () => new Array<number>(n).fill(0));
  for (let i = n - 1; i >= 0; i--) {
    for (let j = i + k - 1; j < n; j++) {
      let best = Infinity;
      // The first remaining pile comes from a block of 1, k, 2k - 1, ... original piles.
      for (let middle = i; middle < j; middle += k - 1) best = Math.min(best, cost[i][middle] + cost[middle + 1][j]);
      if ((j - i) % (k - 1) === 0) best += prefix[j + 1] - prefix[i];
      cost[i][j] = best;
    }
  }
  return cost[0][n - 1];
}
