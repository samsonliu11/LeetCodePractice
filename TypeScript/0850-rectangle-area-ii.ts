// Time: O(n^2)
// Space: O(n)
// Topic: Geometry, Sweep Line
function rectangleArea(rectangles: number[][]): number {
  const edges = [...new Set(rectangles.flatMap(([left, , right]) => [left, right]))].sort((a, b) => a - b);
  const byBottom = [...rectangles].sort((a, b) => a[1] - b[1]);
  // The area reaches 10^18, beyond the exact range of numbers.
  let area = 0n;
  for (let i = 1; i < edges.length; i++) {
    // Within a vertical strip every rectangle spans the full width or is outside.
    let covered = 0;
    let top = 0;
    for (const [left, bottom, right, end] of byBottom) {
      if (left >= edges[i] || right <= edges[i - 1] || end <= top) continue;
      covered += end - Math.max(top, bottom);
      top = end;
    }
    area += BigInt(edges[i] - edges[i - 1]) * BigInt(covered);
  }
  return Number(area % 1_000_000_007n);
}
