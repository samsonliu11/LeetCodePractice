// Time: O(n log n)
// Space: O(n)
// Topic: Geometry, Convex Hull, Sorting
function outerTrees(trees: number[][]): number[][] {
  const order = [...trees].sort((a, b) => a[0] - b[0] || a[1] - b[1]);
  // Positive if a, b, c turn right; trees on a straight edge stay on the fence.
  const turnsRight = (a: number[], b: number[], c: number[]): boolean =>
    (b[0] - a[0]) * (c[1] - b[1]) < (b[1] - a[1]) * (c[0] - b[0]);
  const chain = (points: number[][]): number[][] => {
    const hull: number[][] = [];
    for (const point of points) {
      while (hull.length > 1 && turnsRight(hull[hull.length - 2], hull[hull.length - 1], point)) hull.pop();
      hull.push(point);
    }
    return hull;
  };
  // Both chains contain the extreme trees, and all trees if they are on one line.
  return [...new Set([...chain(order), ...chain(order.toReversed())])];
}
