// Time: O(a * b * 2^b) for groups of a and b points
// Space: O(2^b)
// Topic: Dynamic Programming, Bitmask, Matrix
function connectTwoGroups(cost: number[][]): number {
  const size = 1 << cost[0].length;
  // best[mask] connects all first-group points so far, with exactly mask of the second group used.
  let best = new Array<number>(size).fill(Infinity);
  best[0] = 0;
  for (const row of cost) {
    const next = new Array<number>(size).fill(Infinity);
    for (let mask = 1; mask < size; mask++) {
      row.forEach((price, j) => {
        const bit = 1 << j;
        // The point's first connection reaches a used or a new point; further ones only new points.
        if (mask & bit) next[mask] = Math.min(next[mask], price + Math.min(best[mask], best[mask ^ bit], next[mask ^ bit]));
      });
    }
    best = next;
  }
  return best[size - 1];
}
