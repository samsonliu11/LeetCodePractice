// Time: O(m log m + m * n)
// Space: O(m + n)
// Topic: Simulation, Sorting
function mostBooked(n: number, meetings: number[][]): number {
  const freeAt = new Array<number>(n).fill(0);
  const held = new Array<number>(n).fill(0);
  for (const [start, end] of [...meetings].sort((a, b) => a[0] - b[0])) {
    // The first room free at the start, or else the first of the rooms that become free earliest.
    let room = 0;
    for (let other = 0; other < n; other++) {
      if (freeAt[other] <= start) {
        room = other;
        break;
      }
      if (freeAt[other] < freeAt[room]) room = other;
    }
    freeAt[room] = Math.max(freeAt[room], start) + end - start;
    held[room]++;
  }
  return held.indexOf(Math.max(...held));
}
