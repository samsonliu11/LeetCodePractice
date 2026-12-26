// Time: O(n^2)
// Space: O(n^2)
// Topic: Graph, Dijkstra
function modifiedGraphEdges(n: number, edges: number[][], source: number, destination: number, target: number): number[][] {
  const weight = Array.from({ length: n }, () => new Array<number>(n).fill(Infinity));
  const free = Array.from({ length: n }, () => new Array<boolean>(n).fill(false));
  for (const [a, b, w] of edges) {
    weight[a][b] = weight[b][a] = w < 0 ? 1 : w;
    free[a][b] = free[b][a] = w < 0;
  }

  const shortest = (start: number, onEdge: (node: number, next: number, reached: number) => void): number[] => {
    const distance = new Array<number>(n).fill(Infinity);
    const done = new Array<boolean>(n).fill(false);
    distance[start] = 0;
    for (let round = 0; round < n; round++) {
      let node = -1;
      for (let v = 0; v < n; v++) if (!done[v] && (node < 0 || distance[v] < distance[node])) node = v;
      done[node] = true;
      for (let v = 0; v < n; v++) {
        if (done[v] || weight[node][v] === Infinity) continue;
        onEdge(node, v, distance[node]);
        distance[v] = Math.min(distance[v], distance[node] + weight[node][v]);
      }
    }
    return distance;
  };

  const remaining = shortest(destination, () => {});
  if (remaining[source] > target) return [];
  // Stretch each free edge just enough that no path through it is shorter than the target.
  const distance = shortest(source, (node, next, reached) => {
    const needed = target - reached - remaining[next];
    if (free[node][next] && needed > weight[node][next]) weight[node][next] = weight[next][node] = needed;
  });
  return distance[destination] === target ? edges.map(([a, b]) => [a, b, weight[a][b]]) : [];
}
