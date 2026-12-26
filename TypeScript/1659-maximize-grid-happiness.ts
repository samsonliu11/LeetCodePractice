// Time: O(m * n * I * E * 3^min(m, n)) for I introverts and E extroverts
// Space: O(I * E * 3^min(m, n))
// Topic: Dynamic Programming, Matrix
function getMaxGridHappiness(m: number, n: number, introvertsCount: number, extrovertsCount: number): number {
  const width = Math.min(m, n);
  const profiles = 3 ** width;
  const oldest = profiles / 3;
  // Kinds: 0 empty, 1 introvert, 2 extrovert. A pair of neighbours changes both people's happiness.
  const alone = [0, 120, 40];
  const pair = [
    [0, 0, 0],
    [0, -60, -10],
    [0, -10, 40],
  ];
  // best[(profile * (I + 1) + i) * (E + 1) + e]: the profile holds the last width cells in base 3,
  // the latest in the lowest digit; i and e people have been placed.
  const [rowI, rowE] = [introvertsCount + 1, extrovertsCount + 1];
  let best = new Int32Array(profiles * rowI * rowE).fill(-1);
  best[0] = 0;
  for (let cell = 0; cell < m * n; cell++) {
    const next = new Int32Array(best.length).fill(-1);
    for (let profile = 0; profile < profiles; profile++) {
      const above = Math.floor(profile / oldest);
      const left = cell % width === 0 ? 0 : profile % 3;
      for (let kind = 0; kind < 3; kind++) {
        const gain = alone[kind] + pair[kind][above] + pair[kind][left];
        const [addI, addE] = [kind === 1 ? 1 : 0, kind === 2 ? 1 : 0];
        const after = (profile % oldest) * 3 + kind;
        for (let i = 0; i + addI < rowI; i++) {
          for (let e = 0; e + addE < rowE; e++) {
            const happiness = best[(profile * rowI + i) * rowE + e];
            // Totals of real placements may be negative only by placements that are never optimal.
            if (happiness < 0) continue;
            const to = (after * rowI + i + addI) * rowE + e + addE;
            next[to] = Math.max(next[to], happiness + gain);
          }
        }
      }
    }
    best = next;
  }
  return best.reduce((a, b) => Math.max(a, b));
}
