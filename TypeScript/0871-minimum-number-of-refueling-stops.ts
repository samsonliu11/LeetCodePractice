// Time: O(n log n)
// Space: O(n)
// Topic: Greedy, Heap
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

function minRefuelStops(target: number, startFuel: number, stations: number[][]): number {
  // Negated fuel of the stations already passed; refuelling there is decided in hindsight.
  const passed = new NumberHeap();
  let reach = startFuel;
  let stops = 0;
  for (let next = 0; reach < target; stops++) {
    while (next < stations.length && stations[next][0] <= reach) passed.push(-stations[next++][1]);
    if (passed.size === 0) return -1;
    reach -= passed.pop();
  }
  return stops;
}
