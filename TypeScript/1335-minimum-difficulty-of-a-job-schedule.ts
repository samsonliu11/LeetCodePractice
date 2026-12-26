// Time: O(n * d)
// Space: O(n)
// Topic: Dynamic Programming, Monotonic Stack
function minDifficulty(jobDifficulty: number[], d: number): number {
  const n = jobDifficulty.length;
  if (n < d) return -1;
  // best[i] is the least total difficulty for the first i jobs in the current number of days.
  let best = new Array<number>(n + 1).fill(Infinity);
  best[0] = 0;
  for (let day = 1; day <= d; day++) {
    const next = new Array<number>(n + 1).fill(Infinity);
    // Jobs with decreasing difficulty; start is the best total before a last day whose hardest job
    // is this one, and total the best over this and all earlier entries.
    const stack: { difficulty: number; start: number; total: number }[] = [];
    jobDifficulty.forEach((difficulty, i) => {
      let start = best[i];
      for (let top = stack[stack.length - 1]; top && top.difficulty <= difficulty; top = stack[stack.length - 1]) {
        start = Math.min(start, top.start);
        stack.pop();
      }
      const total = Math.min(start + difficulty, stack[stack.length - 1]?.total ?? Infinity);
      stack.push({ difficulty, start, total });
      next[i + 1] = total;
    });
    best = next;
  }
  return best[n];
}
