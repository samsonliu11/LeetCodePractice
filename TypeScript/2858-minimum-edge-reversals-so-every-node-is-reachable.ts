// Time: O(n)
// Space: O(n)
// Topic: Dynamic Programming, Tree, Breadth-First Search
function minEdgeReversals(n: number, edges: number[][]): number[] {
  // Each entry stores a neighbor and the cost of walking to it: 0 along the edge, 1 against it.
  const neighbors: number[][] = Array.from({ length: n }, () => []);
  for (const [u, v] of edges) {
    neighbors[u].push(v, 0);
    neighbors[v].push(u, 1);
  }
  const parent = new Int32Array(n).fill(-1);
  const change = new Int32Array(n);
  const order = [0];
  let atZero = 0;
  for (const node of order) {
    const adjacent = neighbors[node];
    for (let i = 0; i < adjacent.length; i += 2) {
      const next = adjacent[i];
      if (next === parent[node]) continue;
      parent[next] = node;
      order.push(next);
      atZero += adjacent[i + 1];
      // Moving the root across an edge swaps only that edge's cost.
      change[next] = change[node] + 1 - 2 * adjacent[i + 1];
    }
  }
  return Array.from(change, (delta) => atZero + delta);
}
