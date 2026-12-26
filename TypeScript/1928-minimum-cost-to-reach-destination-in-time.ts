// Time: O(T * (n + E)) for T = maxTime
// Space: O(T * n)
// Topic: Dynamic Programming, Graph
function minCost(maxTime: number, edges: number[][], passingFees: number[]): number {
  const n = passingFees.length;
  const UNREACHABLE = 1 << 30;
  // cost[t * n + v] is the least fee for standing in city v exactly t minutes after the start.
  const cost = new Int32Array((maxTime + 1) * n).fill(UNREACHABLE);
  cost[0] = passingFees[0];
  let best = UNREACHABLE;
  for (let time = 1; time <= maxTime; time++) {
    const now = time * n;
    for (const [x, y, minutes] of edges) {
      if (minutes > time) continue;
      const before = (time - minutes) * n;
      cost[now + x] = Math.min(cost[now + x], cost[before + y] + passingFees[x]);
      cost[now + y] = Math.min(cost[now + y], cost[before + x] + passingFees[y]);
    }
    best = Math.min(best, cost[now + n - 1]);
  }
  return best < UNREACHABLE ? best : -1;
}
