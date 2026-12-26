// Time: O(V * n) for values up to V = 50
// Space: O(V * n)
// Topic: Tree, Number Theory, Breadth-First Search
function getCoprimes(nums: number[], edges: number[][]): number[] {
  const VALUES = 51;
  const gcd = (a: number, b: number): number => (b === 0 ? a : gcd(b, a % b));
  const coprime = Array.from({ length: VALUES }, (_, a) =>
    Array.from({ length: VALUES }, (_, b) => b).filter((b) => b > 0 && gcd(a, b) === 1));

  const n = nums.length;
  const neighbors: number[][] = Array.from({ length: n }, () => []);
  for (const [a, b] of edges) {
    neighbors[a].push(b);
    neighbors[b].push(a);
  }

  const answer = new Array<number>(n).fill(-1);
  const depth = new Int32Array(n);
  const parent = new Int32Array(n).fill(-1);
  // nearest[v * VALUES + x] is the closest node with value x on the path from v up to the root.
  const nearest = new Int32Array(n * VALUES).fill(-1);
  const order = [0];
  for (const node of order) {
    const own = node * VALUES;
    if (node !== 0) {
      const above = parent[node] * VALUES;
      nearest.copyWithin(own, above, above + VALUES);
      for (const value of coprime[nums[node]]) {
        const candidate = nearest[own + value];
        if (candidate >= 0 && (answer[node] < 0 || depth[candidate] > depth[answer[node]])) answer[node] = candidate;
      }
    }
    nearest[own + nums[node]] = node;
    for (const next of neighbors[node]) {
      if (next === parent[node]) continue;
      parent[next] = node;
      depth[next] = depth[node] + 1;
      order.push(next);
    }
  }
  return answer;
}
