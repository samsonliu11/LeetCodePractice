// Time: O(n + E log E)
// Space: O(n + E)
// Topic: Graph, Heap, Dijkstra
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

function minimumWeight(n: number, edges: number[][], src1: number, src2: number, dest: number): number {
  const shortest = (source: number, from: number, to: number): Float64Array => {
    // Compressed adjacency of the graph with every edge read from edge[from] to edge[to].
    const start = new Int32Array(n + 1);
    for (const edge of edges) start[edge[from] + 1]++;
    for (let v = 0; v < n; v++) start[v + 1] += start[v];
    const slot = start.slice();
    const targets = new Int32Array(edges.length);
    const weights = new Int32Array(edges.length);
    for (const edge of edges) {
      const at = slot[edge[from]]++;
      targets[at] = edge[to];
      weights[at] = edge[2];
    }

    const distance = new Float64Array(n).fill(Infinity);
    distance[source] = 0;
    // distance * n + node stays below 10^15 + 10^5 and is therefore exact.
    const heap = new NumberHeap();
    heap.push(source);
    while (heap.size > 0) {
      const entry = heap.pop();
      const node = entry % n;
      const reached = (entry - node) / n;
      if (reached > distance[node]) continue;
      for (let i = start[node]; i < start[node + 1]; i++) {
        const next = reached + weights[i];
        if (next < distance[targets[i]]) {
          distance[targets[i]] = next;
          heap.push(next * n + targets[i]);
        }
      }
    }
    return distance;
  };

  // The two routes share a common tail that starts at some node.
  const from1 = shortest(src1, 0, 1);
  const from2 = shortest(src2, 0, 1);
  const toDest = shortest(dest, 1, 0);
  let best = Infinity;
  for (let v = 0; v < n; v++) best = Math.min(best, from1[v] + from2[v] + toDest[v]);
  return best === Infinity ? -1 : best;
}
