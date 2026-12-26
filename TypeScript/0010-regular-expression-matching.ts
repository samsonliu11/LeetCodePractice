// Time: O(m * n)
// Space: O(m)
// Topic: Dynamic Programming, String
function isMatch(s: string, p: string): boolean {
  const m = s.length;
  // match[i] tells whether s[i..] matches the pattern suffix processed so far.
  let match = new Array<boolean>(m + 1).fill(false);
  match[m] = true;
  for (let j = p.length - 1; j >= 0; j--) {
    const star = p[j] === "*";
    if (star) j--;
    const next = new Array<boolean>(m + 1).fill(false);
    for (let i = m; i >= 0; i--) {
      const fits = i < m && (p[j] === "." || p[j] === s[i]);
      next[i] = star ? match[i] || (fits && next[i + 1]) : fits && match[i + 1];
    }
    match = next;
  }
  return match[0];
}
