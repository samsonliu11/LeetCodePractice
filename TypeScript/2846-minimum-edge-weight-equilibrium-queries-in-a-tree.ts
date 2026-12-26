// Time: O(W * (n + q) + q log n) for weights up to W = 26
// Space: O(W * n)
// Topic: Counting, Tree, Lowest Common Ancestor
function minOperationsQueries(n: number, edges: number[][], queries: number[][]): number[] {
  const WEIGHTS = 26;
  const neighbors: number[][] = Array.from({ length: n }, () => []);
  for (const [a, b, w] of edges) {
    neighbors[a].push(b, w - 1);
    neighbors[b].push(a, w - 1);
  }
  const parent = new Int32Array(n).fill(-1);
  const depth = new Int32Array(n);
  // count[v * WEIGHTS + w] is the number of edges of weight w between the root and v.
  const count = new Int32Array(n * WEIGHTS);
  const order = [0];
  for (const node of order) {
    const adjacent = neighbors[node];
    for (let i = 0; i < adjacent.length; i += 2) {
      const next = adjacent[i];
      if (next === parent[node]) continue;
      parent[next] = node;
      depth[next] = depth[node] + 1;
      count.copyWithin(next * WEIGHTS, node * WEIGHTS, (node + 1) * WEIGHTS);
      count[next * WEIGHTS + adjacent[i + 1]]++;
      order.push(next);
    }
  }
  // head[v] is the top of the heavy path through v; a root path crosses O(log n) of them.
  const size = new Int32Array(n).fill(1);
  for (let i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
  const heavy = new Int32Array(n).fill(-1);
  const head = new Int32Array(n);
  for (let i = 1; i < n; i++) {
    const node = order[i];
    const p = parent[node];
    if (heavy[p] < 0 || size[node] > size[heavy[p]]) heavy[p] = node;
  }
  for (let i = 1; i < n; i++) head[order[i]] = heavy[parent[order[i]]] === order[i] ? head[parent[order[i]]] : order[i];

  return queries.map(([a, b]) => {
    let [x, y] = [a, b];
    while (head[x] !== head[y]) {
      if (depth[head[x]] >= depth[head[y]]) x = parent[head[x]];
      else y = parent[head[y]];
    }
    const top = depth[x] < depth[y] ? x : y;
    let most = 0;
    for (let w = 0; w < WEIGHTS; w++) {
      most = Math.max(most, count[a * WEIGHTS + w] + count[b * WEIGHTS + w] - 2 * count[top * WEIGHTS + w]);
    }
    return depth[a] + depth[b] - 2 * depth[top] - most;
  });
}
