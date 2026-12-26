// Time: O(n^3)
// Space: O(n^2)
// Topic: Dynamic Programming, Matrix, Prefix Sum
function maximumScore(grid: number[][]): number {
  const n = grid.length;
  // best[before][height]: the last two columns are black down to these heights, and all columns
  // but the last one are already scored.
  let best = Array.from({ length: n + 1 }, () => new Array<number>(n + 1).fill(-Infinity));
  best[0].fill(0);
  for (let col = 0; col < n; col++) {
    const prefix = [0];
    for (const row of grid) prefix.push(prefix[prefix.length - 1] + row[col]);
    const next = Array.from({ length: n + 1 }, () => new Array<number>(n + 1).fill(-Infinity));
    for (let height = 0; height <= n; height++) {
      // The white cells next to a black one reach down to the taller neighbour.
      const gain = (neighbour: number): number => Math.max(0, prefix[neighbour] - prefix[height]);
      const taller = new Array<number>(n + 2).fill(-Infinity);
      for (let before = n; before >= 0; before--) {
        taller[before] = Math.max(taller[before + 1], best[before][height] + gain(before));
      }
      let shorter = -Infinity;
      for (let after = 0; after <= n; after++) {
        shorter = Math.max(shorter, best[after][height]);
        next[height][after] = Math.max(taller[after], shorter + gain(after));
      }
    }
    best = next;
  }
  return Math.max(...best.map((row) => row[0]));
}
