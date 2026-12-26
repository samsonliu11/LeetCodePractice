// Time: O(c^3) for c cuts
// Space: O(c^2)
// Topic: Dynamic Programming, Interval DP
function minCost(n: number, cuts: number[]): number {
  const marks = [0, ...cuts, n].sort((a, b) => a - b);
  // cost[i][j] is the least cost of all cuts strictly between marks i and j.
  const cost = marks.map(() => new Array<number>(marks.length).fill(0));
  for (let i = marks.length - 3; i >= 0; i--) {
    for (let j = i + 2; j < marks.length; j++) {
      let best = Infinity;
      for (let first = i + 1; first < j; first++) best = Math.min(best, cost[i][first] + cost[first][j]);
      cost[i][j] = best + marks[j] - marks[i];
    }
  }
  return cost[0][marks.length - 1];
}
