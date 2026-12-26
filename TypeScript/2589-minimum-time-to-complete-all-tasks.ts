// Time: O(n log n + n * T) for times up to T
// Space: O(n + T)
// Topic: Greedy, Sorting, Intervals
function findMinimumTime(tasks: number[][]): number {
  const order = [...tasks].sort((a, b) => a[1] - b[1]);
  const on = new Uint8Array(order[order.length - 1][1] + 1);
  let total = 0;
  for (const [start, end, duration] of order) {
    let missing = duration;
    for (let time = start; time <= end; time++) missing -= on[time];
    // Later tasks end no earlier, so running as late as possible serves them best.
    for (let time = end; missing > 0; time--) {
      if (on[time]) continue;
      on[time] = 1;
      missing--;
      total++;
    }
  }
  return total;
}
