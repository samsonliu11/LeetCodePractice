// Time: O(n log C + L log C) for L laps and lap times bounded by C
// Space: O(L)
// Topic: Dynamic Programming, Greedy
function minimumFinishTime(tires: number[][], changeTime: number, numLaps: number): number {
  // single[x] is the least time for x laps in a row on one tire, as long as that can be useful.
  const single = [0];
  for (const [first, factor] of tires) {
    let lap = first;
    let total = 0;
    // A lap slower than changing to a fresh copy of the same tire is never worth it.
    for (let laps = 1; laps <= numLaps && lap <= first + changeTime; laps++) {
      total += lap;
      single[laps] = Math.min(single[laps] ?? Infinity, total);
      lap *= factor;
    }
  }

  const best = [-changeTime];
  for (let laps = 1; laps <= numLaps; laps++) {
    let time = Infinity;
    for (let last = 1; last <= laps && last < single.length; last++) {
      time = Math.min(time, best[laps - last] + changeTime + single[last]);
    }
    best.push(time);
  }
  return best[numLaps];
}
