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

function maxPerformance(n: number, speed: number[], efficiency: number[], k: number): number {
  const order = Array.from({ length: n }, (_, i) => i).sort((a, b) => efficiency[b] - efficiency[a]);
  const team = new NumberHeap();
  let total = 0;
  // Performances reach 10^18, beyond the exact range of numbers.
  let best = 0n;
  for (const i of order) {
    total += speed[i];
    team.push(speed[i]);
    if (team.size > k) total -= team.pop();
    const performance = BigInt(total) * BigInt(efficiency[i]);
    if (performance > best) best = performance;
  }
  return Number(best % 1_000_000_007n);
}
