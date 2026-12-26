// Time: O(n log n)
// Space: O(n)
// Topic: Sweep Line, Fenwick Tree, Hash Table
function maxRectangleArea(xCoord: number[], yCoord: number[]): number {
  const n = xCoord.length;
  const ys = [...new Set(yCoord)].sort((a, b) => a - b);
  const rankOf = new Map(ys.map((y, i) => [y, i + 1]));
  const rank = yCoord.map((y) => rankOf.get(y) ?? 0);
  const order = xCoord.map((_, i) => i).sort((a, b) => xCoord[a] - xCoord[b] || yCoord[a] - yCoord[b]);

  // Counts the points swept so far by rank of y.
  const fenwick = new Int32Array(ys.length + 1);
  const below = (y: number): number => {
    let total = 0;
    for (; y > 0; y -= y & -y) total += fenwick[y];
    return total;
  };
  // For each vertical side, a pair of neighbours in one column: its latest x and the number of
  // points between the two heights up to there.
  const sides = new Map<number, { x: number; count: number }>();
  let best = -1;
  for (let from = 0, to = 0; from < n; from = to) {
    const x = xCoord[order[from]];
    for (; to < n && xCoord[order[to]] === x; to++) {
      for (let y = rank[order[to]]; y <= ys.length; y += y & -y) fenwick[y]++;
    }
    for (let i = from + 1; i < to; i++) {
      const [low, high] = [order[i - 1], order[i]];
      const key = rank[low] * (n + 1) + rank[high];
      const count = below(rank[high]) - below(rank[low] - 1);
      const side = sides.get(key);
      // Only the two new corners may have been added since the opposite side.
      if (side && count === side.count + 2) best = Math.max(best, (x - side.x) * (yCoord[high] - yCoord[low]));
      sides.set(key, { x, count });
    }
  }
  return best;
}
