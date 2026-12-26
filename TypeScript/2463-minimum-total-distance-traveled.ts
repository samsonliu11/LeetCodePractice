// Time: O(m log m + n log n + m * n)
// Space: O(n)
// Topic: Dynamic Programming, Sorting, Monotonic Queue
function minimumTotalDistance(robot: number[], factory: number[][]): number {
  const robots = [...robot].sort((a, b) => a - b);
  const factories = [...factory].sort((a, b) => a[0] - b[0]);
  const n = robots.length;
  // best[i] is the least total distance to repair the first i robots with the factories so far.
  let best = new Array<number>(n + 1).fill(Infinity);
  best[0] = 0;
  for (const [position, limit] of factories) {
    const next = [...best];
    // offset is the distance of all earlier robots to this factory, so a group's distance is a
    // difference of offsets. The queue keeps possible group starts with increasing base values.
    const queue = [{ start: 0, base: best[0] }];
    let head = 0;
    let offset = 0;
    for (let end = 1; end <= n; end++) {
      offset += Math.abs(robots[end - 1] - position);
      while (head < queue.length && queue[head].start < end - limit) head++;
      if (head < queue.length) next[end] = Math.min(next[end], queue[head].base + offset);
      const base = best[end] - offset;
      while (queue.length > head && queue[queue.length - 1].base >= base) queue.pop();
      queue.push({ start: end, base });
    }
    best = next;
  }
  return best[n];
}
