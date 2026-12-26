// Time: O(n * alpha(n))
// Space: O(n)
// Topic: Graph, Union-Find
function findRedundantDirectedConnection(edges: number[][]): number[] {
  const n = edges.length;
  const parentEdge = new Int32Array(n + 1).fill(-1);
  let first = -1;
  let second = -1;
  edges.forEach(([, child], i) => {
    if (parentEdge[child] >= 0) [first, second] = [parentEdge[child], i];
    else parentEdge[child] = i;
  });

  const root = Int32Array.from({ length: n + 1 }, (_, i) => i);
  const find = (x: number): number => {
    while (root[x] !== x) x = root[x] = root[root[x]];
    return x;
  };
  for (let i = 0; i < n; i++) {
    if (i === second) continue;
    const [a, b] = [find(edges[i][0]), find(edges[i][1])];
    // A cycle that survives without the second candidate must contain the first one.
    if (a === b) return edges[first >= 0 ? first : i];
    root[b] = a;
  }
  return edges[second];
}
