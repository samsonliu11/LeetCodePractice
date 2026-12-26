// Time: O(n)
// Space: O(n)
// Topic: Geometry, Hash Table
function isRectangleCover(rectangles: number[][]): boolean {
  const key = (x: number, y: number): number => (x + 100_000) * 200_001 + y + 100_000;
  let [left, bottom, right, top] = rectangles[0];
  let area = 0;
  // Points that are a corner of an odd number of rectangles.
  const odd = new Set<number>();
  for (const [x, y, a, b] of rectangles) {
    left = Math.min(left, x);
    bottom = Math.min(bottom, y);
    right = Math.max(right, a);
    top = Math.max(top, b);
    area += (a - x) * (b - y);
    for (const corner of [key(x, y), key(x, b), key(a, y), key(a, b)]) {
      if (!odd.delete(corner)) odd.add(corner);
    }
  }
  // Odd corners only at the four outer ones make the coverage parity that of the bounding box; so
  // every point inside is covered, and by the area only once.
  const outer = [key(left, bottom), key(left, top), key(right, bottom), key(right, top)];
  return area === (right - left) * (top - bottom) && odd.size === 4 && outer.every((corner) => odd.has(corner));
}
