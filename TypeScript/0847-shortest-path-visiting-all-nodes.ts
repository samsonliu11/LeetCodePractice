// Time: O(n^2 * 2^n)
// Space: O(n * 2^n)
// Topic: Breadth-First Search, Bitmask, Graph
function shortestPathLength(graph: number[][]): number {
  const n = graph.length;
  const full = (1 << n) - 1;
  const seen = new Uint8Array(n << n);
  let layer: number[] = [];
  // A state packs the visited set and the current node.
  for (let node = 0; node < n; node++) {
    layer.push((1 << node) * n + node);
    seen[(1 << node) * n + node] = 1;
  }
  for (let length = 0; ; length++) {
    const next: number[] = [];
    for (const state of layer) {
      const visited = Math.floor(state / n);
      if (visited === full) return length;
      for (const node of graph[state % n]) {
        const after = (visited | (1 << node)) * n + node;
        if (seen[after]) continue;
        seen[after] = 1;
        next.push(after);
      }
    }
    layer = next;
  }
}
