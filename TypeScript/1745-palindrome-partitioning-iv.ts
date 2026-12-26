// Time: O(n^2)
// Space: O(n)
// Topic: String, Manacher
function checkPartitioning(s: string): boolean {
  const n = s.length;
  // radius[c] is the palindrome radius at center c of the text with gaps between characters.
  const radius = new Int32Array(2 * n + 1);
  let center = 0;
  let right = 0;
  for (let c = 0; c <= 2 * n; c++) {
    let r = c < right ? Math.min(right - c, radius[2 * center - c]) : 0;
    while (c - r > 0 && c + r < 2 * n && ((c + r) % 2 === 1 || s[(c - r) / 2 - 1] === s[(c + r) / 2])) r++;
    radius[c] = r;
    if (c + r > right) {
      center = c;
      right = c + r;
    }
  }
  const palindrome = (start: number, end: number): boolean => radius[start + end] >= end - start;

  const suffixes: number[] = [];
  for (let start = 2; start < n; start++) if (palindrome(start, n)) suffixes.push(start);
  for (let end = 1; end < n - 1; end++) {
    if (!palindrome(0, end)) continue;
    for (const start of suffixes) if (start > end && palindrome(end, start)) return true;
  }
  return false;
}
