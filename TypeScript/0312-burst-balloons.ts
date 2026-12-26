// Time: O(n^3)
// Space: O(n^2)
// Topic: Dynamic Programming, Interval DP
function maxCoins(nums: number[]): number {
  const values = [1, ...nums, 1];
  const n = values.length;
  // best[left][right] is the most coins from bursting everything strictly between the two.
  const best = Array.from({ length: n }, () => new Array<number>(n).fill(0));
  for (let left = n - 3; left >= 0; left--) {
    for (let right = left + 2; right < n; right++) {
      const ends = values[left] * values[right];
      // The balloon burst last still has both ends as neighbours.
      for (let last = left + 1; last < right; last++) {
        best[left][right] = Math.max(best[left][right], best[left][last] + best[last][right] + ends * values[last]);
      }
    }
  }
  return best[0][n - 1];
}
