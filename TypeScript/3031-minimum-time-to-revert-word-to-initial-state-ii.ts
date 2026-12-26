// Time: O(n)
// Space: O(n)
// Topic: String, String Matching
function minimumTimeToInitialState(word: string, k: number): number {
  const n = word.length;
  const border = new Int32Array(n);
  for (let i = 1, length = 0; i < n; i++) {
    while (length > 0 && word.charCodeAt(i) !== word.charCodeAt(length)) length = border[length - 1];
    if (word.charCodeAt(i) === word.charCodeAt(length)) length++;
    border[i] = length;
  }
  // The surviving suffix must be a prefix, so the longest border at a multiple of k is optimal.
  for (let length = border[n - 1]; length > 0; length = border[length - 1]) {
    if ((n - length) % k === 0) return (n - length) / k;
  }
  return Math.ceil(n / k);
}
