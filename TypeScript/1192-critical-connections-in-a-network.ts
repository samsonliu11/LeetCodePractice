// Time: O(n + E)
// Space: O(n + E)
// Topic: Graph, Depth-First Search, Bridge Finding
function criticalConnections(n: number, connections: number[][]): number[][] {
  // Compressed adjacency: the edges of v occupy positions start[v] to start[v + 1] - 1.
  const start = new Int32Array(n + 2);
  for (const [a, b] of connections) {
    start[a + 2]++;
    start[b + 2]++;
  }
  for (let v = 2; v <= n + 1; v++) start[v] += start[v - 1];
  const edges = new Int32Array(2 * connections.length);
  connections.forEach(([a, b], id) => {
    edges[start[a + 1]++] = id;
    edges[start[b + 1]++] = id;
  });

  const next = start.slice();
  const order = new Int32Array(n);
  const low = new Int32Array(n);
  const parentEdge = new Int32Array(n).fill(-1);
  const stack = new Int32Array(n);
  const bridges: number[][] = [];
  let depth = 1;
  let clock = 1;
  order[0] = low[0] = clock;
  while (depth > 0) {
    const node = stack[depth - 1];
    if (next[node] < start[node + 1]) {
      const id = edges[next[node]++];
      if (id === parentEdge[node]) continue;
      const [a, b] = connections[id];
      const other = a === node ? b : a;
      if (order[other] > 0) {
        low[node] = Math.min(low[node], order[other]);
      } else {
        order[other] = low[other] = ++clock;
        parentEdge[other] = id;
        stack[depth++] = other;
      }
      continue;
    }
    depth--;
    if (depth === 0) break;
    const parent = stack[depth - 1];
    // Nothing below node reaches above it, so the edge to its parent is the only link.
    if (low[node] === order[node]) bridges.push(connections[parentEdge[node]]);
    low[parent] = Math.min(low[parent], low[node]);
  }
  return bridges;
}
