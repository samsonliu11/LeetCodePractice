// Time: O(E log E + Q log Q + (E + Q) * alpha(n))
// Space: O(n + E + Q)
// Topic: Sorting, Graph, Union-Find
function distanceLimitedPathsExist(n: number, edgeList: number[][], queries: number[][]): boolean[] {
  const root = Int32Array.from({ length: n }, (_, i) => i);
  const find = (x: number): number => {
    while (root[x] !== x) x = root[x] = root[root[x]];
    return x;
  };
  const edges = [...edgeList].sort((a, b) => a[2] - b[2]);
  const order = queries.map((_, i) => i).sort((a, b) => queries[a][2] - queries[b][2]);
  const answer = new Array<boolean>(queries.length).fill(false);
  let used = 0;
  for (const i of order) {
    const [p, q, limit] = queries[i];
    for (; used < edges.length && edges[used][2] < limit; used++) root[find(edges[used][0])] = find(edges[used][1]);
    answer[i] = find(p) === find(q);
  }
  return answer;
}
