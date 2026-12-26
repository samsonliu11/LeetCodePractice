// Time: O(m + n)
// Space: O(1)
// Topic: Hash Table, Sliding Window
function minWindow(s: string, t: string): string {
  // need[c] is how many more copies of c the current window requires; negative means surplus.
  const need = new Int32Array(128);
  for (let i = 0; i < t.length; i++) need[t.charCodeAt(i)]++;
  let missing = t.length;
  let bestStart = 0;
  let bestLength = Infinity;
  let start = 0;
  for (let end = 0; end < s.length; end++) {
    if (need[s.charCodeAt(end)]-- > 0) missing--;
    while (missing === 0) {
      if (end - start + 1 < bestLength) {
        bestLength = end - start + 1;
        bestStart = start;
      }
      if (++need[s.charCodeAt(start++)] > 0) missing++;
    }
  }
  return bestLength === Infinity ? "" : s.slice(bestStart, bestStart + bestLength);
}
