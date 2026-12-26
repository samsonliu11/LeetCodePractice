// Time: O(m * n * log(m * n))
// Space: O(m * n)
// Topic: Heap, Breadth-First Search, Matrix
class NumberHeap {
  private readonly items: number[] = [];

  get size(): number {
    return this.items.length;
  }

  push(value: number): void {
    const items = this.items;
    let i = items.length;
    items.push(value);
    while (i > 0) {
      const parent = (i - 1) >> 1;
      if (items[parent] <= value) break;
      items[i] = items[parent];
      i = parent;
    }
    items[i] = value;
  }

  pop(): number {
    const items = this.items;
    const top = items[0];
    const value = items.pop() ?? 0;
    if (items.length === 0) return top;
    let i = 0;
    for (let child = 1; child < items.length; child = 2 * i + 1) {
      if (child + 1 < items.length && items[child + 1] < items[child]) child++;
      if (items[child] >= value) break;
      items[i] = items[child];
      i = child;
    }
    items[i] = value;
    return top;
  }
}

function trapRainWater(heightMap: number[][]): number {
  const [rows, cols] = [heightMap.length, heightMap[0].length];
  const cells = rows * cols;
  const seen = new Uint8Array(cells);
  // Border of the region reached from outside, keyed by water level and cell.
  const border = new NumberHeap();
  const enter = (row: number, col: number, level: number): number => {
    const cell = row * cols + col;
    if (row < 0 || row === rows || col < 0 || col === cols || seen[cell]) return 0;
    seen[cell] = 1;
    const height = heightMap[row][col];
    border.push(Math.max(level, height) * cells + cell);
    return Math.max(0, level - height);
  };
  for (let row = 0; row < rows; row++) for (const col of [0, cols - 1]) enter(row, col, 0);
  for (let col = 0; col < cols; col++) for (const row of [0, rows - 1]) enter(row, col, 0);

  // Water in a cell rises to the lowest possible maximum on a way out, found by lowest level first.
  let volume = 0;
  while (border.size > 0) {
    const entry = border.pop();
    const cell = entry % cells;
    const level = Math.floor(entry / cells);
    const row = Math.floor(cell / cols);
    const col = cell % cols;
    volume += enter(row - 1, col, level) + enter(row + 1, col, level) + enter(row, col - 1, level) + enter(row, col + 1, level);
  }
  return volume;
}
