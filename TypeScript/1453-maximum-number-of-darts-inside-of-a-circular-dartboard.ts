// Time: O(n^3)
// Space: O(1)
// Topic: Geometry, Math
function numPoints(darts: number[][], r: number): number {
  let best = 1;
  // An optimal board can be moved until two of its darts are on the border, unless it holds one.
  for (const [ax, ay] of darts) {
    for (const [bx, by] of darts) {
      const [dx, dy] = [bx - ax, by - ay];
      const squared = dx * dx + dy * dy;
      if (squared === 0 || squared > 4 * r * r) continue;
      // With a as origin, the center is (d + root * perpendicular(d)) / 2; the other center comes
      // from the swapped pair. A dart p is on the board exactly if near <= side * root.
      const root = Math.sqrt((4 * r * r - squared) / squared);
      let count = 0;
      for (const [x, y] of darts) {
        const [px, py] = [x - ax, y - ay];
        const near = px * (px - dx) + py * (py - dy);
        const side = py * dx - px * dy;
        const slack = side * root - near;
        // Close cases, such as darts on the border, are decided exactly by comparing squares.
        if (Math.abs(slack) > 1e-3 ? slack > 0 : inOrder(near, side, 4 * r * r - squared, squared)) count++;
      }
      best = Math.max(best, count);
    }
  }
  return best;
}

// Whether near <= side * sqrt(top / bottom).
function inOrder(near: number, side: number, top: number, bottom: number): boolean {
  const left = BigInt(near) ** 2n * BigInt(bottom);
  const right = BigInt(side) ** 2n * BigInt(top);
  if (near <= 0) return side >= 0 || right <= left;
  return side > 0 && left <= right;
}
