// Time: O(n^3)
// Space: O(n^2)
// Topic: Dynamic Programming, Matrix
function cherryPickup(grid: number[][]): number {
  const n = grid.length;
  // The way back is a second way there. best[a][b] has both paths at the same distance from the
  // start, in rows a and b; index 0 is a border.
  let best = Array.from({ length: n + 1 }, () => new Array<number>(n + 1).fill(-Infinity));
  best[1][1] = grid[0][0];
  for (let distance = 1; distance <= 2 * n - 2; distance++) {
    const next = Array.from({ length: n + 1 }, () => new Array<number>(n + 1).fill(-Infinity));
    const low = Math.max(0, distance - n + 1);
    const high = Math.min(n - 1, distance);
    for (let a = low; a <= high; a++) {
      for (let b = low; b <= high; b++) {
        const [first, second] = [grid[a][distance - a], grid[b][distance - b]];
        if (first < 0 || second < 0) continue;
        const before = Math.max(best[a + 1][b + 1], best[a][b + 1], best[a + 1][b], best[a][b]);
        next[a + 1][b + 1] = before + first + (a === b ? 0 : second);
      }
    }
    best = next;
  }
  return Math.max(0, best[n][n]);
}
