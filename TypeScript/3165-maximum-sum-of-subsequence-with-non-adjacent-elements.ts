// Time: O(n + q log n)
// Space: O(n)
// Topic: Dynamic Programming, Segment Tree
function maximumSumSubsequence(nums: number[], queries: number[][]): number {
  let size = 1;
  while (size < nums.length) size *= 2;
  // best[4 * v + 2 * l + r] is the best sum in block v where the left end may be used
  // only if l = 1 and the right end only if r = 1.
  const best = new Float64Array(8 * size);
  const combine = (node: number): void => {
    const [a, b] = [8 * node, 8 * node + 4];
    for (let l = 0; l < 2; l++) {
      for (let r = 0; r < 2; r++) {
        // At most one of the two elements at the seam may be used.
        best[4 * node + 2 * l + r] = Math.max(best[a + 2 * l] + best[b + 2 + r], best[a + 2 * l + 1] + best[b + r]);
      }
    }
  };
  nums.forEach((value, i) => (best[4 * (size + i) + 3] = Math.max(value, 0)));
  for (let node = size - 1; node > 0; node--) combine(node);

  // The total stays below 5e4 * 2.5e9 = 1.25e14, so one final reduction is exact.
  let total = 0;
  for (const [position, value] of queries) {
    let node = size + position;
    best[4 * node + 3] = Math.max(value, 0);
    for (node >>= 1; node > 0; node >>= 1) combine(node);
    total += best[7];
  }
  return total % 1_000_000_007;
}
