// Time: O(n log n)
// Space: O(n)
// Topic: Geometry, Sliding Window, Sorting
function visiblePoints(points: number[][], angle: number, location: number[]): number {
  const directions: number[] = [];
  let here = 0;
  for (const [x, y] of points) {
    if (x === location[0] && y === location[1]) here++;
    else directions.push(Math.atan2(y - location[1], x - location[0]));
  }
  const n = directions.length;
  const sorted = Float64Array.from(directions).sort();
  // The tolerance is far above rounding errors and below differences of distinct lattice angles.
  const width = (angle * Math.PI) / 180 + 1e-12;
  let best = 0;
  // A view starts at some point's direction and may continue past a full turn.
  for (let start = 0, end = 0; start < n; start++) {
    while (end < start + n && sorted[end % n] + (end < n ? 0 : 2 * Math.PI) - sorted[start] <= width) end++;
    best = Math.max(best, end - start);
  }
  return best + here;
}
