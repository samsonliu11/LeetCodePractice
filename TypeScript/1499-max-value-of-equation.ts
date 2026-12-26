// Time: O(n)
// Space: O(n)
// Topic: Monotonic Queue, Sliding Window
function findMaxValueOfEquation(points: number[][], k: number): number {
  // For i < j the value is (y_i - x_i) + (y_j + x_j). The queue holds earlier points with
  // decreasing y - x.
  const queue = new Int32Array(points.length);
  let head = 0;
  let tail = 0;
  let best = -Infinity;
  points.forEach(([x, y], j) => {
    while (head < tail && points[queue[head]][0] < x - k) head++;
    if (head < tail) best = Math.max(best, points[queue[head]][1] - points[queue[head]][0] + x + y);
    while (head < tail && points[queue[tail - 1]][1] - points[queue[tail - 1]][0] <= y - x) tail--;
    queue[tail++] = j;
  });
  return best;
}
