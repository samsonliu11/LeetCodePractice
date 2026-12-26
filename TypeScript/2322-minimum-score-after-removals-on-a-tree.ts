// Time: O(n^2)
// Space: O(n)
// Topic: Tree, Bit Manipulation, Depth-First Search
function minimumScore(nums: number[], edges: number[][]): number {
  const n = nums.length;
  const neighbors: number[][] = Array.from({ length: n }, () => []);
  for (const [a, b] of edges) {
    neighbors[a].push(b);
    neighbors[b].push(a);
  }
  // Preorder positions: the subtree at position i covers positions i to end[i] - 1.
  const parent = new Int32Array(n).fill(-1);
  const position = new Int32Array(n);
  const order: number[] = [];
  const stack = [0];
  for (let node = stack.pop(); node !== undefined; node = stack.pop()) {
    position[node] = order.length;
    order.push(node);
    for (const next of neighbors[node]) {
      if (next === parent[node]) continue;
      parent[next] = node;
      stack.push(next);
    }
  }
  const xor = order.map((node) => nums[node]);
  const end = order.map((_, i) => i + 1);
  for (let i = n - 1; i > 0; i--) {
    const up = position[parent[order[i]]];
    xor[up] ^= xor[i];
    end[up] = Math.max(end[up], end[i]);
  }

  let best = Infinity;
  for (let i = 1; i < n; i++) {
    for (let j = i + 1; j < n; j++) {
      const inner = xor[j];
      // Position j lies either inside the subtree of i or in a disjoint one.
      const middle = j < end[i] ? xor[i] ^ inner : xor[i];
      const outer = xor[0] ^ inner ^ middle;
      best = Math.min(best, Math.max(inner, middle, outer) - Math.min(inner, middle, outer));
    }
  }
  return best;
}
