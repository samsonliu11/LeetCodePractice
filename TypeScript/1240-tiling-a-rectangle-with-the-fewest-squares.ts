// Time: O(S * w^2 * b) for S reachable skylines of width w, each improved at most b times
// Space: O(S)
// Topic: Backtracking, Memoization
function tilingRectangle(n: number, m: number): number {
  const width = Math.min(n, m);
  const height = Math.max(n, m);
  const skyline = new Array<number>(width).fill(0);
  // Fewest squares with which each skyline has been reached so far.
  const reached = new Map<number, number>();
  let best = n * m;

  const search = (used: number): void => {
    let left = 0;
    // Heights are at most 13, so the packed skyline stays below 14^13 < 2^53.
    let key = 0;
    skyline.forEach((level, i) => {
      key = key * 14 + level;
      if (level < skyline[left]) left = i;
    });
    const low = skyline[left];
    if (low === height) {
      best = Math.min(best, used);
      return;
    }
    if (used + 1 >= best || used >= (reached.get(key) ?? Infinity)) return;
    reached.set(key, used);
    // Some square covers the leftmost lowest cell with its corner; larger ones are tried first.
    let room = 1;
    while (left + room < width && skyline[left + room] === low) room++;
    for (let side = Math.min(room, height - low); side > 0; side--) {
      skyline.fill(low + side, left, left + side);
      search(used + 1);
      skyline.fill(low, left, left + side);
    }
  };
  search(0);
  return best;
}
