// Time: O((n + q) log n)
// Space: O(n)
// Topic: Tree, Bitmask, Fenwick Tree, Lowest Common Ancestor
function palindromePath(n: number, edges: number[][], s: string, queries: string[]): boolean[] {
  const neighbors: number[][] = Array.from({ length: n }, () => []);
  for (const [u, v] of edges) {
    neighbors[u].push(v);
    neighbors[v].push(u);
  }
  const parent = new Int32Array(n).fill(-1);
  const depth = new Int32Array(n);
  const order = [0];
  for (const node of order) {
    for (const next of neighbors[node]) {
      if (next === parent[node]) continue;
      parent[next] = node;
      depth[next] = depth[node] + 1;
      order.push(next);
    }
  }
  const size = new Int32Array(n).fill(1);
  for (let i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
  const heavy = new Int32Array(n).fill(-1);
  for (let i = 1; i < n; i++) {
    const p = parent[order[i]];
    if (heavy[p] < 0 || size[order[i]] > size[heavy[p]]) heavy[p] = order[i];
  }
  // Subtree v occupies positions enter[v] to enter[v] + size[v] - 1.
  const enter = new Int32Array(n);
  const free = new Int32Array(n);
  const head = new Int32Array(n);
  enter[0] = 1;
  free[0] = 2;
  for (let i = 1; i < n; i++) {
    const node = order[i];
    const p = parent[node];
    enter[node] = free[p];
    free[p] += size[node];
    free[node] = enter[node] + 1;
    head[node] = heavy[p] === node ? head[p] : node;
  }

  const fenwick = new Int32Array(n + 2);
  const toggle = (node: number, mask: number): void => {
    for (let i = enter[node]; i <= n; i += i & -i) fenwick[i] ^= mask;
    for (let i = enter[node] + size[node]; i <= n; i += i & -i) fenwick[i] ^= mask;
  };
  // Parity mask of the letters between the root and the node.
  const parity = (node: number): number => {
    let mask = 0;
    for (let i = enter[node]; i > 0; i -= i & -i) mask ^= fenwick[i];
    return mask;
  };
  const letter = Int32Array.from(s, (c) => 1 << (c.charCodeAt(0) - 97));
  letter.forEach((mask, node) => toggle(node, mask));

  const answer: boolean[] = [];
  for (const query of queries) {
    const [type, first, second] = query.split(" ");
    const u = Number(first);
    if (type === "update") {
      const mask = 1 << (second.charCodeAt(0) - 97);
      toggle(u, letter[u] ^ mask);
      letter[u] = mask;
      continue;
    }
    let [x, y] = [u, Number(second)];
    const odd = parity(x) ^ parity(y);
    while (head[x] !== head[y]) {
      if (depth[head[x]] >= depth[head[y]]) x = parent[head[x]];
      else y = parent[head[y]];
    }
    const mask = odd ^ letter[depth[x] < depth[y] ? x : y];
    answer.push((mask & (mask - 1)) === 0);
  }
  return answer;
}
