// Time: O(n log n)
// Space: O(n)
// Topic: Greedy, Heap, Sorting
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

function mincostToHireWorkers(quality: number[], wage: number[], k: number): number {
  const rate = (i: number): number => wage[i] / quality[i];
  // The most demanding worker sets the rate, so any k workers up to there can be hired at it.
  const order = quality.map((_, i) => i).sort((a, b) => rate(a) - rate(b));
  const group = new NumberHeap();
  let total = 0;
  let cost = Infinity;
  for (const i of order) {
    total += quality[i];
    group.push(-quality[i]);
    if (group.size > k) total += group.pop();
    if (group.size === k) cost = Math.min(cost, total * rate(i));
  }
  return cost;
}
