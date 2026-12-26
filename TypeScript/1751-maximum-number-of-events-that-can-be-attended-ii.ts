// Time: O(n log n + n * k)
// Space: O(n)
// Topic: Dynamic Programming, Binary Search, Intervals
function maxValue(events: number[][], k: number): number {
  const order = [...events].sort((a, b) => a[1] - b[1]);
  const n = order.length;
  // compatible[i] is the number of events that end before event i starts.
  const compatible = order.map(([start]) => {
    let low = 0;
    let high = n;
    while (low < high) {
      const middle = (low + high) >> 1;
      if (order[middle][1] < start) low = middle + 1;
      else high = middle;
    }
    return low;
  });

  // best[i] is the largest value from the first i events with the current allowance.
  let best = new Float64Array(n + 1);
  for (let allowed = 1; allowed <= k; allowed++) {
    const next = new Float64Array(n + 1);
    for (let i = 0; i < n; i++) next[i + 1] = Math.max(next[i], best[compatible[i]] + order[i][2]);
    best = next;
  }
  return best[n];
}
