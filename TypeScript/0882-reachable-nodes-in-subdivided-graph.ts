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

function reachableNodes(edges: number[][], maxMoves: number, n: number): number {
  const neighbors: number[][] = Array.from({ length: n }, () => []);
  for (const [u, v, inner] of edges) {
    neighbors[u].push(v, inner + 1);
    neighbors[v].push(u, inner + 1);
  }
  const distance = new Array<number>(n).fill(Infinity);
  distance[0] = 0;
  // Heap entries pack a distance and a node into one exact integer.
  const heap = new NumberHeap();
  heap.push(0);
  while (heap.size > 0) {
    const entry = heap.pop();
    const node = entry % n;
    const reached = (entry - node) / n;
    if (reached > distance[node]) continue;
    const adjacent = neighbors[node];
    for (let i = 0; i < adjacent.length; i += 2) {
      const next = reached + adjacent[i + 1];
      if (next <= maxMoves && next < distance[adjacent[i]]) {
        distance[adjacent[i]] = next;
        heap.push(next * n + adjacent[i]);
      }
    }
  }

  let total = distance.filter((value) => value <= maxMoves).length;
  for (const [u, v, inner] of edges) {
    const fromU = Math.max(0, maxMoves - distance[u]);
    const fromV = Math.max(0, maxMoves - distance[v]);
    total += Math.min(inner, fromU + fromV);
  }
  return total;
}
