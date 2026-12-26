// Time: O(m * n * D) for length differences up to D = 1000
// Space: O(m * n * D)
// Topic: Dynamic Programming, String, Memoization
function possiblyEquals(s1: string, s2: string): boolean {
  const m = s1.length;
  const n = s2.length;
  // A digit run adds at most 999 and is only entered once the other side has caught up.
  const LIMIT = 1000;
  const seen = new Uint8Array((m + 1) * (n + 1) * (2 * LIMIT + 1));
  const digit = (s: string, i: number): boolean => s[i] >= "0" && s[i] <= "9";

  // lead is the number of original characters by which s1's prefix is longer than s2's.
  const visit = (i: number, j: number, lead: number): boolean => {
    const state = (i * (n + 1) + j) * (2 * LIMIT + 1) + lead + LIMIT;
    if (seen[state]) return false;
    seen[state] = 1;
    if (i === m && j === n) return lead === 0;
    if (i < m && digit(s1, i)) {
      for (let k = i, length = 0; k < m && digit(s1, k); k++) {
        length = length * 10 + Number(s1[k]);
        if (visit(k + 1, j, lead + length)) return true;
      }
      return false;
    }
    if (j < n && digit(s2, j)) {
      for (let k = j, length = 0; k < n && digit(s2, k); k++) {
        length = length * 10 + Number(s2[k]);
        if (visit(i, k + 1, lead - length)) return true;
      }
      return false;
    }
    if (lead > 0) return j < n && visit(i, j + 1, lead - 1);
    if (lead < 0) return i < m && visit(i + 1, j, lead + 1);
    return i < m && j < n && s1[i] === s2[j] && visit(i + 1, j + 1, 0);
  };
  return visit(0, 0, 0);
}
