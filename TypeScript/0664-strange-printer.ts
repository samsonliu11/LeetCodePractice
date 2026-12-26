// Time: O(n^3)
// Space: O(n^2)
// Topic: Dynamic Programming, Interval DP
function strangePrinter(s: string): number {
  const n = s.length;
  // turns[i][j] covers s[i..j); the turn that prints s[i] may also print later equal characters.
  const turns = Array.from({ length: n + 1 }, () => new Array<number>(n + 1).fill(0));
  for (let i = n - 1; i >= 0; i--) {
    for (let j = i + 1; j <= n; j++) {
      let best = 1 + turns[i + 1][j];
      for (let k = i + 1; k < j; k++) {
        if (s[k] === s[i]) best = Math.min(best, turns[i + 1][k] + turns[k][j]);
      }
      turns[i][j] = best;
    }
  }
  return turns[0][n];
}
