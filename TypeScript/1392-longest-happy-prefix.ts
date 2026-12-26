// Time: O(n)
// Space: O(n)
// Topic: String, KMP
function longestPrefix(s: string): string {
  const border = new Int32Array(s.length);
  for (let i = 1; i < s.length; i++) {
    let length = border[i - 1];
    while (length > 0 && s[i] !== s[length]) length = border[length - 1];
    border[i] = s[i] === s[length] ? length + 1 : 0;
  }
  return s.slice(0, border[s.length - 1]);
}
