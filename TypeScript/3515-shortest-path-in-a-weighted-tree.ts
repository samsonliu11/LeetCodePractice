// Time: O((n + q) log n)
// Space: O(n)
// Topic: Tree, Fenwick Tree, Depth-First Search
function treeQueries(n: number, edges: number[][], queries: number[][]): number[] {
  const neighbors: number[][] = Array.from({ length: n + 1 }, () => []);
  for (const [u, v] of edges) {
    neighbors[u].push(v);
    neighbors[v].push(u);
  }
  // Preorder positions make every subtree the interval enter[v] to leave[v].
  const parent = new Int32Array(n + 1);
  const enter = new Int32Array(n + 1);
  const leave = new Int32Array(n + 1);
  const order: number[] = [];
  const stack = [1];
  for (let node = stack.pop(); node !== undefined; node = stack.pop()) {
    order.push(node);
    enter[node] = leave[node] = order.length;
    for (const next of neighbors[node]) {
      if (next === parent[node]) continue;
      parent[next] = node;
      stack.push(next);
    }
  }
  for (let i = n - 1; i > 0; i--) leave[parent[order[i]]] = Math.max(leave[parent[order[i]]], leave[order[i]]);

  const fenwick = new Int32Array(n + 2);
  const add = (position: number, change: number): void => {
    for (; position <= n + 1; position += position & -position) fenwick[position] += change;
  };
  const weight = new Int32Array(n + 1);
  // An edge contributes its weight to every node below it.
  const assign = (u: number, v: number, w: number): void => {
    const child = parent[v] === u ? v : u;
    add(enter[child], w - weight[child]);
    add(leave[child] + 1, weight[child] - w);
    weight[child] = w;
  };
  for (const [u, v, w] of edges) assign(u, v, w);

  const answer: number[] = [];
  for (const [type, u, v, w] of queries) {
    if (type === 1) {
      assign(u, v, w);
      continue;
    }
    let distance = 0;
    for (let position = enter[u]; position > 0; position -= position & -position) distance += fenwick[position];
    answer.push(distance);
  }
  return answer;
}
