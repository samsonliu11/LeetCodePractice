// Time: O(n + m)
// Space: O(n + m)
// Topic: String, String Matching
function minStartingIndex(s: string, pattern: string): number {
  const n = s.length;
  const m = pattern.length;

  // z[i] is the length of the longest common prefix of text and text[i..].
  const zFunction = (text: string): Int32Array => {
    const z = new Int32Array(text.length);
    for (let i = 1, left = 0, right = 0; i < text.length; i++) {
      let length = i < right ? Math.min(right - i, z[i - left]) : 0;
      while (i + length < text.length && text.charCodeAt(length) === text.charCodeAt(i + length)) length++;
      z[i] = length;
      if (i + length > right) {
        left = i;
        right = i + length;
      }
    }
    return z;
  };
  const reverse = (text: string): string => [...text].reverse().join("");

  const forward = zFunction(`${pattern}#${s}`);
  const backward = zFunction(`${reverse(pattern)}#${reverse(s)}`);
  for (let i = 0; i + m <= n; i++) {
    const prefix = forward[m + 1 + i];
    const suffix = backward[m + 1 + n - i - m];
    // A full match reports m on both sides.
    if (prefix + suffix >= m - 1) return i;
  }
  return -1;
}
