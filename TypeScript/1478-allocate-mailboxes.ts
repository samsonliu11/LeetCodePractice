// Time: O(n^2 * k)
// Space: O(n^2)
// Topic: Dynamic Programming, Sorting, Math
function minDistance(houses: number[], k: number): number {
  const sorted = [...houses].sort((a, b) => a - b);
  const n = sorted.length;
  // cost[i][j] serves houses i..j from their median: the outer pair adds its distance.
  const cost = Array.from({ length: n + 1 }, () => new Array<number>(n).fill(0));
  for (let i = n - 2; i >= 0; i--) {
    for (let j = i + 1; j < n; j++) cost[i][j] = cost[i + 1][j - 1] + sorted[j] - sorted[i];
  }

  // best[i] is the least total distance for the first i houses.
  let best = new Array<number>(n + 1).fill(Infinity);
  best[0] = 0;
  for (let boxes = 1; boxes <= k; boxes++) {
    const next = [...best];
    for (let end = 1; end <= n; end++) {
      for (let start = 0; start < end; start++) next[end] = Math.min(next[end], best[start] + cost[start][end - 1]);
    }
    best = next;
  }
  return best[n];
}
