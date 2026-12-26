// Time: O(n^2)
// Space: O(n^2)
// Topic: String, Sorting, Recursion
function makeLargestSpecial(s: string): string {
  const parts: string[] = [];
  let balance = 0;
  let start = 0;
  for (let i = 0; i < s.length; i++) {
    balance += s[i] === "1" ? 1 : -1;
    if (balance > 0) continue;
    // An indivisible special string is a special string wrapped in 1 and 0.
    parts.push(`1${makeLargestSpecial(s.slice(start + 1, i))}0`);
    start = i + 1;
  }
  return parts.sort().reverse().join("");
}
