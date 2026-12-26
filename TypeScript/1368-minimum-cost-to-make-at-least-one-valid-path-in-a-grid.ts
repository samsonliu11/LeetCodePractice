// Time: O(m * n)
// Space: O(m * n)
// Topic: Graph, Matrix, Zero-One BFS
function minCost(grid: number[][]): number {
  const m = grid.length;
  const n = grid[0].length;
  const steps = [[0, 1], [0, -1], [1, 0], [-1, 0]];
  const done = new Uint8Array(m * n);
  let level = [0];
  for (let cost = 0; level.length > 0; cost++) {
    const next: number[] = [];
    // Free moves extend the level while it is being scanned.
    for (let head = 0; head < level.length; head++) {
      const cell = level[head];
      if (done[cell]) continue;
      done[cell] = 1;
      if (cell === m * n - 1) return cost;
      const i = Math.floor(cell / n);
      const j = cell % n;
      steps.forEach(([di, dj], direction) => {
        const [x, y] = [i + di, j + dj];
        if (x < 0 || x >= m || y < 0 || y >= n || done[x * n + y]) return;
        if (grid[i][j] === direction + 1) level.push(x * n + y);
        else next.push(x * n + y);
      });
    }
    level = next;
  }
  return -1;
}
