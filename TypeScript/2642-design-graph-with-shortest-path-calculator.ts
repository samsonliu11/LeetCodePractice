// Time: O(n^2) to build and per query, O(1) per added edge
// Space: O(n^2)
// Topic: Graph, Design, Dijkstra
class Graph {
  private readonly cost: number[][];

  constructor(n: number, edges: number[][]) {
    this.cost = Array.from({ length: n }, () => new Array<number>(n).fill(Infinity));
    for (const edge of edges) this.addEdge(edge);
  }

  addEdge(edge: number[]): void {
    this.cost[edge[0]][edge[1]] = edge[2];
  }

  shortestPath(node1: number, node2: number): number {
    const n = this.cost.length;
    const distance = new Array<number>(n).fill(Infinity);
    const done = new Array<boolean>(n).fill(false);
    distance[node1] = 0;
    for (;;) {
      let node = -1;
      for (let v = 0; v < n; v++) {
        if (!done[v] && distance[v] < (node < 0 ? Infinity : distance[node])) node = v;
      }
      if (node < 0) return -1;
      if (node === node2) return distance[node];
      done[node] = true;
      for (let v = 0; v < n; v++) distance[v] = Math.min(distance[v], distance[node] + this.cost[node][v]);
    }
  }
}
