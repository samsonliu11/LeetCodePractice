// Time: O((n + E) * alpha(n))
// Space: O(n)
// Topic: Graph, Union-Find
function maxNumEdgesToRemove(n: number, edges: number[][]): number {
  const find = (root: Int32Array, x: number): number => {
    while (root[x] !== x) x = root[x] = root[root[x]];
    return x;
  };
  const join = (root: Int32Array, a: number, b: number): boolean => {
    const [x, y] = [find(root, a), find(root, b)];
    root[x] = y;
    return x !== y;
  };

  const shared = Int32Array.from({ length: n + 1 }, (_, i) => i);
  let kept = 0;
  let components = n;
  // A shared edge helps both people, so those are taken first.
  for (const [type, u, v] of edges) {
    if (type === 3 && join(shared, u, v)) {
      kept++;
      components--;
    }
  }
  for (const person of [1, 2]) {
    const own = shared.slice();
    let left = components;
    for (const [type, u, v] of edges) {
      if (type === person && join(own, u, v)) {
        kept++;
        left--;
      }
    }
    if (left > 1) return -1;
  }
  return edges.length - kept;
}
