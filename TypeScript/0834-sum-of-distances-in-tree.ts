// Time: O(n)
// Space: O(n)
// Topic: Dynamic Programming, Tree
function sumOfDistancesInTree(n: number, edges: number[][]): number[] {
  const neighbors: number[][] = Array.from({ length: n }, () => []);
  for (const [a, b] of edges) {
    neighbors[a].push(b);
    neighbors[b].push(a);
  }
  const parent = new Int32Array(n).fill(-1);
  const order = [0];
  for (const node of order) {
    for (const next of neighbors[node]) {
      if (next === parent[node]) continue;
      parent[next] = node;
      order.push(next);
    }
  }
  const size = new Int32Array(n).fill(1);
  const answer = new Array<number>(n).fill(0);
  for (let i = n - 1; i > 0; i--) {
    const node = order[i];
    size[parent[node]] += size[node];
    answer[0] += size[node];
  }
  // Moving the root to a child brings its subtree one step closer and everything else one step away.
  for (let i = 1; i < n; i++) answer[order[i]] = answer[parent[order[i]]] + n - 2 * size[order[i]];
  return answer;
}
