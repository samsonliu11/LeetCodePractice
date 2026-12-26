// Time: O(n log n)
// Space: O(n)
// Topic: Dynamic Programming, Binary Search, Intervals
function jobScheduling(startTime: number[], endTime: number[], profit: number[]): number {
  const order = startTime.map((_, i) => i).sort((a, b) => endTime[a] - endTime[b]);
  // best[i] is the maximum profit using only the first i jobs by end time.
  const best = [0];
  order.forEach((job, i) => {
    let low = 0;
    let high = i;
    while (low < high) {
      const middle = (low + high) >> 1;
      if (endTime[order[middle]] <= startTime[job]) low = middle + 1;
      else high = middle;
    }
    best.push(Math.max(best[i], best[low] + profit[job]));
  });
  return best[order.length];
}
