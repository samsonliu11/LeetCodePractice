// Time: O(rows * cols^2)
// Space: O(cols^2)
// Topic: Dynamic Programming, Matrix
function cherryPickup(grid: number[][]): number {
  const cols = grid[0].length;
  const width = cols + 2;
  // best[a * width + b] has the robots in columns a and b, counted from 1 inside a border.
  let best = new Float64Array(width * width).fill(-Infinity);
  best[width + cols] = grid[0][0] + grid[0][cols - 1];
  for (const row of grid.slice(1)) {
    const next = new Float64Array(width * width).fill(-Infinity);
    for (let a = 1; a <= cols; a++) {
      for (let b = 1; b <= cols; b++) {
        let before = -Infinity;
        for (let from = (a - 1) * width + b; from <= (a + 1) * width + b; from += width) {
          before = Math.max(before, best[from - 1], best[from], best[from + 1]);
        }
        next[a * width + b] = before + row[a - 1] + (a === b ? 0 : row[b - 1]);
      }
    }
    best = next;
  }
  return best.reduce((a, b) => Math.max(a, b));
}
