// Time: O(n + g)
// Space: O(n + g)
// Topic: Dynamic Programming, Hash Table, Tree
function rootCount(edges: number[][], guesses: number[][], k: number): number {
  const n = edges.length + 1;
  const neighbors: number[][] = Array.from({ length: n }, () => []);
  for (const [a, b] of edges) {
    neighbors[a].push(b);
    neighbors[b].push(a);
  }
  const guessed = new Set(guesses.map(([parent, child]) => parent * n + child));

  const parent = new Int32Array(n).fill(-1);
  const order = [0];
  // correct[v] is first relative to root 0: crossing an edge only changes guesses about that edge.
  const correct = new Int32Array(n);
  let atZero = 0;
  for (const node of order) {
    for (const next of neighbors[node]) {
      if (next === parent[node]) continue;
      parent[next] = node;
      order.push(next);
      const down = guessed.has(node * n + next) ? 1 : 0;
      const up = guessed.has(next * n + node) ? 1 : 0;
      atZero += down;
      correct[next] = correct[node] - down + up;
    }
  }
  return correct.reduce((roots, change) => roots + (atZero + change >= k ? 1 : 0), 0);
}
