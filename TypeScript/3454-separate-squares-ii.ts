// Time: O(n log n)
// Space: O(n)
// Topic: Sweep Line, Segment Tree, Geometry
function separateSquares(squares: number[][]): number {
  const xs = [...new Set(squares.flatMap(([x, , side]) => [x, x + side]))].sort((a, b) => a - b);
  const index = new Map(xs.map((x, i) => [x, i]));
  // Squares covering a node's whole block, and the length covered within the block. A square is
  // removed over the same nodes as it was added, so nothing has to be pushed down.
  const full = new Int32Array(4 * xs.length);
  const covered = new Float64Array(4 * xs.length);
  const update = (node: number, from: number, to: number, a: number, b: number, change: number): void => {
    if (a <= from && to <= b) {
      full[node] += change;
    } else {
      const middle = (from + to) >> 1;
      if (a < middle) update(2 * node, from, middle, a, b, change);
      if (b > middle) update(2 * node + 1, middle, to, a, b, change);
    }
    if (full[node] > 0) covered[node] = xs[to] - xs[from];
    else covered[node] = to - from > 1 ? covered[2 * node] + covered[2 * node + 1] : 0;
  };

  const events = squares.flatMap(([x, y, side]) => {
    const [a, b] = [index.get(x) ?? 0, index.get(x + side) ?? 0];
    return [
      { y, a, b, change: 1 },
      { y: y + side, a, b, change: -1 },
    ];
  });
  events.sort((a, b) => a.y - b.y);

  // Horizontal strips with a constant covered width; areas are integers below 10^15.
  const strips: { bottom: number; width: number; below: number }[] = [];
  let area = 0;
  events.forEach(({ y, a, b, change }, i) => {
    if (i > 0 && y > events[i - 1].y) {
      strips.push({ bottom: events[i - 1].y, width: covered[1], below: area });
      area += covered[1] * (y - events[i - 1].y);
    }
    update(1, 0, xs.length - 1, a, b, change);
  });
  // The last strip that starts with less than half of the area contains the line.
  const strip = strips.findLast(({ below }) => 2 * below < area) ?? strips[0];
  return strip.bottom + (area / 2 - strip.below) / strip.width;
}
