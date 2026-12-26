// Time: O(n log n)
// Space: O(n)
// Topic: Intervals, Segment Tree
function fallingSquares(positions: number[][]): number[] {
  const edges = [...new Set(positions.flatMap(([left, side]) => [left, left + side]))].sort((a, b) => a - b);
  const index = new Map(edges.map((x, i) => [x, i]));
  let size = 1;
  while (size < edges.length) size *= 2;
  // raised[v] applies to all slabs below v; tallest[v] also includes everything recorded deeper.
  const raised = new Float64Array(2 * size);
  const tallest = new Float64Array(2 * size);

  const highest = (node: number, from: number, to: number, a: number, b: number): number => {
    if (a <= from && to <= b) return tallest[node];
    const middle = (from + to) >> 1;
    let height = raised[node];
    if (a < middle) height = Math.max(height, highest(2 * node, from, middle, a, b));
    if (b > middle) height = Math.max(height, highest(2 * node + 1, middle, to, a, b));
    return height;
  };
  const raise = (node: number, from: number, to: number, a: number, b: number, height: number): void => {
    tallest[node] = Math.max(tallest[node], height);
    if (a <= from && to <= b) {
      raised[node] = height;
      return;
    }
    const middle = (from + to) >> 1;
    if (a < middle) raise(2 * node, from, middle, a, b, height);
    if (b > middle) raise(2 * node + 1, middle, to, a, b, height);
  };

  return positions.map(([left, side]) => {
    const [a, b] = [index.get(left) ?? 0, index.get(left + side) ?? 0];
    raise(1, 0, size, a, b, highest(1, 0, size, a, b) + side);
    return tallest[1];
  });
}
