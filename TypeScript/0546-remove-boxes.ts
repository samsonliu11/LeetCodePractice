// Time: O(n^4) worst case with a small constant, usually far less
// Space: O(n^3)
// Topic: Dynamic Programming, Memoization, Interval DP
function removeBoxes(boxes: number[]): number {
  // Boxes grouped into maximal runs; runs of equal color are linked left to right.
  const colors: number[] = [];
  const sizes: number[] = [];
  for (const color of boxes) {
    if (color === colors[colors.length - 1]) {
      sizes[sizes.length - 1]++;
    } else {
      colors.push(color);
      sizes.push(1);
    }
  }
  const runs = colors.length;
  const nextSame = colors.map((color, i) => colors.indexOf(color, i + 1));

  // solve(l, r, extra): best score for runs l..r when extra boxes of l's color are attached before l.
  const width = boxes.length + 1;
  const memo = new Int32Array(runs * runs * width);
  const solve = (left: number, right: number, extra: number): number => {
    if (left > right) return 0;
    const key = (left * runs + right) * width + extra;
    if (memo[key] > 0) return memo[key];
    const together = extra + sizes[left];
    let best = together * together + solve(left + 1, right, 0);
    for (let next = nextSame[left]; next >= 0 && next <= right; next = nextSame[next]) {
      best = Math.max(best, solve(left + 1, next - 1, 0) + solve(next, right, together));
    }
    memo[key] = best;
    return best;
  };
  return solve(0, runs - 1, 0);
}
