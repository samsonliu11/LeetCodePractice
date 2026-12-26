// Time: O(C * (n + E)) for C = 26 colors
// Space: O(C * n + E)
// Topic: Dynamic Programming, Graph, Topological Sort
function largestPathValue(colors: string, edges: number[][]): number {
  const n = colors.length;
  const next: number[][] = Array.from({ length: n }, () => []);
  const incoming = new Int32Array(n);
  for (const [a, b] of edges) {
    next[a].push(b);
    incoming[b]++;
  }
  // count[v * 26 + c] is the most nodes of color c on a path that ends at v.
  const count = new Int32Array(n * 26);
  const order: number[] = [];
  for (let v = 0; v < n; v++) if (incoming[v] === 0) order.push(v);
  let best = 0;
  for (let head = 0; head < order.length; head++) {
    const node = order[head];
    const own = ++count[node * 26 + colors.charCodeAt(node) - 97];
    // The most frequent color of an optimal path can be assumed to end it.
    best = Math.max(best, own);
    for (const target of next[node]) {
      for (let c = 0; c < 26; c++) {
        if (count[node * 26 + c] > count[target * 26 + c]) count[target * 26 + c] = count[node * 26 + c];
      }
      if (--incoming[target] === 0) order.push(target);
    }
  }
  return order.length === n ? best : -1;
}
