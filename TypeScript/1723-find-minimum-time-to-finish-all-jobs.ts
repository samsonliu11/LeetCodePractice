// Time: O(P(n, k)) for the P partitions of n jobs into at most k groups, usually pruned to a few
// Space: O(n + k)
// Topic: Backtracking, Branch and Bound
function minimumTimeRequired(jobs: number[], k: number): number {
  // Long jobs first, so that hopeless assignments exceed the best result early.
  const order = [...jobs].sort((a, b) => b - a);
  const total = order.reduce((a, b) => a + b, 0);
  const bound = Math.max(order[0], Math.ceil(total / k));
  const loads = new Array<number>(k).fill(0);
  let best = total;

  const assign = (i: number, longest: number): void => {
    if (longest >= best || best === bound) return;
    if (i === order.length) {
      best = longest;
      return;
    }
    for (let worker = 0; worker < k; worker++) {
      // Workers with equal loads are interchangeable.
      if (loads.indexOf(loads[worker]) < worker) continue;
      loads[worker] += order[i];
      assign(i + 1, Math.max(longest, loads[worker]));
      loads[worker] -= order[i];
    }
  };
  assign(0, 0);
  return best;
}
