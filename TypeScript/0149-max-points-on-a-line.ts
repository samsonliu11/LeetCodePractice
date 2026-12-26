// Time: O(n^2 log C) for coordinates up to C
// Space: O(n)
// Topic: Geometry, Hash Table, Math
function maxPoints(points: number[][]): number {
  let best = 0;
  points.forEach(([x, y], i) => {
    // Later points by exact direction, reduced to lowest terms and one of two opposite signs.
    const directions = new Map<number, number>();
    let most = 0;
    for (let j = i + 1; j < points.length; j++) {
      let [dx, dy] = [points[j][0] - x, points[j][1] - y];
      let [divisor, rest] = [dx, dy];
      while (rest !== 0) [divisor, rest] = [rest, divisor % rest];
      divisor = Math.abs(divisor) * (dx < 0 || (dx === 0 && dy < 0) ? -1 : 1);
      dx /= divisor;
      dy /= divisor;
      const key = dx * 100_000 + dy;
      const count = (directions.get(key) ?? 0) + 1;
      directions.set(key, count);
      most = Math.max(most, count);
    }
    best = Math.max(best, most + 1);
  });
  return best;
}
