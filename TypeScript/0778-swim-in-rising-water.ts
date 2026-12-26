// Time: O(n^2 * alpha(n))
// Space: O(n^2)
// Topic: Graph, Matrix, Union-Find
function swimInWater(grid: number[][]): number {
  const n = grid.length;
  // Elevations are a permutation, so cells can be flooded in counting order.
  const cellAt = new Int32Array(n * n);
  grid.forEach((row, i) => row.forEach((height, j) => (cellAt[height] = i * n + j)));

  const root = Int32Array.from({ length: n * n }, (_, i) => i);
  const find = (x: number): number => {
    while (root[x] !== x) x = root[x] = root[root[x]];
    return x;
  };
  for (let time = 0; time < n * n; time++) {
    const cell = cellAt[time];
    const [i, j] = [Math.floor(cell / n), cell % n];
    if (i > 0 && grid[i - 1][j] < time) root[find(cell)] = find(cell - n);
    if (i < n - 1 && grid[i + 1][j] < time) root[find(cell)] = find(cell + n);
    if (j > 0 && grid[i][j - 1] < time) root[find(cell)] = find(cell - 1);
    if (j < n - 1 && grid[i][j + 1] < time) root[find(cell)] = find(cell + 1);
    if (find(0) === find(n * n - 1)) return time;
  }
  return n * n - 1;
}
