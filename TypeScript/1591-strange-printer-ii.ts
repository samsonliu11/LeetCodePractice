// Time: O(C * m * n) for C colors
// Space: O(C^2)
// Topic: Graph, Matrix, Topological Sort
function isPrintable(targetGrid: number[][]): boolean {
  const COLORS = 61;
  const top = new Array<number>(COLORS).fill(Infinity);
  const left = new Array<number>(COLORS).fill(Infinity);
  const bottom = new Array<number>(COLORS).fill(-1);
  const right = new Array<number>(COLORS).fill(-1);
  targetGrid.forEach((row, i) => row.forEach((color, j) => {
    top[color] = Math.min(top[color], i);
    bottom[color] = Math.max(bottom[color], i);
    left[color] = Math.min(left[color], j);
    right[color] = Math.max(right[color], j);
  }));

  // Every other color visible inside a color's bounding box was printed later.
  const later = Array.from({ length: COLORS }, () => new Set<number>());
  for (let color = 0; color < COLORS; color++) {
    for (let i = top[color]; i <= bottom[color]; i++) {
      for (let j = left[color]; j <= right[color]; j++) {
        if (targetGrid[i][j] !== color) later[color].add(targetGrid[i][j]);
      }
    }
  }

  const incoming = new Array<number>(COLORS).fill(0);
  for (const colors of later) for (const color of colors) incoming[color]++;
  const ready: number[] = [];
  for (let color = 0; color < COLORS; color++) if (incoming[color] === 0) ready.push(color);
  for (let head = 0; head < ready.length; head++) {
    for (const color of later[ready[head]]) if (--incoming[color] === 0) ready.push(color);
  }
  return ready.length === COLORS;
}
