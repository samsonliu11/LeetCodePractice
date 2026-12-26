// Time: O(n log n)
// Space: O(n)
// Topic: Sweep Line, Heap
class NumberHeap {
  private readonly items: number[] = [];

  get size(): number {
    return this.items.length;
  }

  peek(): number {
    return this.items[0];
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

function getSkyline(buildings: number[][]): number[][] {
  const byHeight = [...buildings].sort((a, b) => b[2] - a[2]);
  const byLeft = byHeight.map((_, rank) => rank).sort((a, b) => byHeight[a][0] - byHeight[b][0]);
  const edges = [...new Set(buildings.flatMap(([left, right]) => [left, right]))].sort((a, b) => a - b);

  // Started buildings by height rank; those that have ended are removed once they reach the top.
  const started = new NumberHeap();
  const skyline: number[][] = [];
  let next = 0;
  let previous = 0;
  for (const x of edges) {
    while (next < byLeft.length && byHeight[byLeft[next]][0] <= x) started.push(byLeft[next++]);
    while (started.size > 0 && byHeight[started.peek()][1] <= x) started.pop();
    const height = started.size > 0 ? byHeight[started.peek()][2] : 0;
    if (height !== previous) skyline.push([x, height]);
    previous = height;
  }
  return skyline;
}
