// Time: O(n)
// Space: O(1)
// Topic: Geometry, Math
function isSelfCrossing(distance: number[]): boolean {
  // The first crossing is always between a move and one of the 3 to 5 moves before it.
  const d = (i: number): number => (i >= 0 ? distance[i] : 0);
  for (let i = 3; i < distance.length; i++) {
    const turnedIn = d(i - 1) <= d(i - 3);
    // The move reaches the one 3 before.
    if (turnedIn && d(i) >= d(i - 2)) return true;
    // It runs along its own line into the one 4 before.
    if (i >= 4 && d(i - 1) === d(i - 3) && d(i) + d(i - 4) >= d(i - 2)) return true;
    // It passes the end of the one 4 before and reaches the one 5 before.
    if (
      i >= 5 &&
      turnedIn &&
      d(i - 2) >= d(i - 4) &&
      d(i) + d(i - 4) >= d(i - 2) &&
      d(i - 1) + d(i - 5) >= d(i - 3)
    ) {
      return true;
    }
  }
  return false;
}
