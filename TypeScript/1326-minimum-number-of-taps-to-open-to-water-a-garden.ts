// Time: O(n)
// Space: O(n)
// Topic: Greedy, Intervals
function minTaps(n: number, ranges: number[]): number {
  const farthest = new Array<number>(n + 1).fill(0);
  ranges.forEach((radius, i) => {
    const left = Math.max(0, i - radius);
    farthest[left] = Math.max(farthest[left], i + radius);
  });

  let taps = 0;
  let watered = 0;
  let reach = 0;
  for (let x = 0; watered < n; x++) {
    reach = Math.max(reach, farthest[x]);
    if (x < watered) continue;
    if (reach === x) return -1;
    watered = reach;
    taps++;
  }
  return taps;
}
