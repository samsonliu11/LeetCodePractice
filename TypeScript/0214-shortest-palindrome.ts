// Time: O(n)
// Space: O(n)
// Topic: String, KMP
function shortestPalindrome(s: string): string {
  const reversed = [...s].reverse().join("");
  // The longest border of s + "#" + reverse(s) is the longest palindromic prefix of s.
  const text = `${s}#${reversed}`;
  const border = new Int32Array(text.length);
  for (let i = 1; i < text.length; i++) {
    let length = border[i - 1];
    while (length > 0 && text[i] !== text[length]) length = border[length - 1];
    border[i] = text[i] === text[length] ? length + 1 : 0;
  }
  return reversed.slice(0, s.length - border[text.length - 1]) + s;
}
