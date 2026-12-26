// Time: O((n + k) log k)
// Space: O(k)
// Topic: Heap, Simulation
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

function busiestServers(k: number, arrival: number[], load: number[]): number[] {
  // A free server s is keyed by the next request number that is congruent to s modulo k. The key
  // never falls behind: request number key would have been handled by s itself.
  const free = new NumberHeap();
  for (let server = 0; server < k; server++) free.push(server);
  // Finish time and server packed into one number below 2 * 10^14.
  const busy = new NumberHeap();
  const handled = new Array<number>(k).fill(0);
  for (let i = 0; i < arrival.length; i++) {
    while (busy.size > 0 && Math.floor(busy.peek() / k) <= arrival[i]) {
      const server = busy.pop() % k;
      free.push(i + ((((server - i) % k) + k) % k));
    }
    if (free.size === 0) continue;
    const server = free.pop() % k;
    handled[server]++;
    busy.push((arrival[i] + load[i]) * k + server);
  }
  const most = handled.reduce((a, b) => Math.max(a, b));
  return handled.flatMap((count, server) => (count === most ? [server] : []));
}
