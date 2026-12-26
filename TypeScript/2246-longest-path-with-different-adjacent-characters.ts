// Time: O(n)
// Space: O(n)
// Topic: Dynamic Programming, String, Tree, Topological Sort
function longestPath(parent: number[], s: string): number {
  const n = parent.length;
  const waiting = new Int32Array(n);
  for (let node = 1; node < n; node++) waiting[parent[node]]++;
  const ready: number[] = [];
  for (let node = 0; node < n; node++) if (waiting[node] === 0) ready.push(node);
  // arm[v] is the longest valid path that starts at v and continues into a finished child.
  const arm = new Int32Array(n).fill(1);
  let best = 1;
  for (const node of ready) {
    if (node === 0) break;
    const p = parent[node];
    if (s[node] !== s[p]) {
      best = Math.max(best, arm[p] + arm[node]);
      arm[p] = Math.max(arm[p], arm[node] + 1);
    }
    if (--waiting[p] === 0) ready.push(p);
  }
  return best;
}
