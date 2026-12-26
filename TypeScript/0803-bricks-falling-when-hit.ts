// Time: O((m * n + h) * alpha(m * n))
// Space: O(m * n)
// Topic: Graph, Matrix, Union-Find
function hitBricks(grid: number[][], hits: number[][]): number[] {
  const m = grid.length;
  const n = grid[0].length;
  const roof = m * n;
  const brick = new Uint8Array(m * n);
  grid.forEach((row, i) => row.forEach((cell, j) => (brick[i * n + j] = cell)));
  for (const [i, j] of hits) brick[i * n + j] = 0;

  const root = Int32Array.from({ length: roof + 1 }, (_, i) => i);
  const size = new Int32Array(roof + 1).fill(1);
  const find = (x: number): number => {
    while (root[x] !== x) x = root[x] = root[root[x]];
    return x;
  };
  const union = (a: number, b: number): void => {
    let [x, y] = [find(a), find(b)];
    if (x === y) return;
    if (size[x] < size[y]) [x, y] = [y, x];
    root[y] = x;
    size[x] += size[y];
  };
  const attach = (i: number, j: number): void => {
    const cell = i * n + j;
    if (i === 0) union(cell, roof);
    if (i > 0 && brick[cell - n]) union(cell, cell - n);
    if (i < m - 1 && brick[cell + n]) union(cell, cell + n);
    if (j > 0 && brick[cell - 1]) union(cell, cell - 1);
    if (j < n - 1 && brick[cell + 1]) union(cell, cell + 1);
  };
  for (let i = 0; i < m; i++) for (let j = 0; j < n; j++) if (brick[i * n + j]) attach(i, j);

  // Restoring bricks backwards turns falling into joining the roof component.
  const fallen = new Array<number>(hits.length).fill(0);
  for (let h = hits.length - 1; h >= 0; h--) {
    const [i, j] = hits[h];
    if (grid[i][j] === 0) continue;
    const before = size[find(roof)];
    brick[i * n + j] = 1;
    attach(i, j);
    fallen[h] = Math.max(0, size[find(roof)] - before - 1);
  }
  return fallen;
}
