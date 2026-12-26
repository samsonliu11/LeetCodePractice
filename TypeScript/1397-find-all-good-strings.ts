// Time: O(n * m) for evil length m and a fixed alphabet
// Space: O(m)
// Topic: Dynamic Programming, String, KMP
function findGoodStrings(n: number, s1: string, s2: string, evil: string): number {
  const MOD = 1_000_000_007;
  const m = evil.length;
  const code = (s: string, i: number): number => s.charCodeAt(i) - 97;

  // step[k][c] is the matched evil prefix after appending c to a string that matched k characters.
  const step: number[][] = [];
  let fallback = 0;
  for (let k = 0; k < m; k++) {
    const row = k === 0 ? new Array<number>(26).fill(0) : [...step[fallback]];
    row[code(evil, k)] = k + 1;
    step.push(row);
    if (k > 0) fallback = step[fallback][code(evil, k)];
  }

  // Counts good strings that do not exceed the bound.
  const countUpTo = (bound: string): number => {
    let free = new Array<number>(m).fill(0);
    let tight = 0;
    for (let i = 0; i < n; i++) {
      const next = new Array<number>(m).fill(0);
      for (let k = 0; k < m; k++) {
        if (free[k] === 0) continue;
        for (let c = 0; c < 26; c++) if (step[k][c] < m) next[step[k][c]] += free[k];
      }
      if (tight < m) {
        const limit = code(bound, i);
        for (let c = 0; c < limit; c++) if (step[tight][c] < m) next[step[tight][c]]++;
        tight = step[tight][limit];
      }
      free = next.map((ways) => ways % MOD);
    }
    return free.reduce((total, ways) => total + ways, tight < m ? 1 : 0);
  };

  const lowerIsGood = s1.includes(evil) ? 0 : 1;
  return (((countUpTo(s2) - countUpTo(s1) + lowerIsGood) % MOD) + MOD) % MOD;
}
