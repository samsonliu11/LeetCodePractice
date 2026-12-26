// Time: O(n)
// Space: O(1)
// Topic: Dynamic Programming, String
function numDecodings(s: string): number {
  const MOD = 1_000_000_007;
  const single = (c: string): number => (c === "*" ? 9 : c === "0" ? 0 : 1);
  const pair = (a: string, b: string): number => {
    if (a === "*") return b === "*" ? 15 : b <= "6" ? 2 : 1;
    if (a === "1") return b === "*" ? 9 : 1;
    if (a === "2") return b === "*" ? 6 : b <= "6" ? 1 : 0;
    return 0;
  };
  let previous = 1;
  let current = single(s[0]);
  for (let i = 1; i < s.length; i++) {
    const next = (current * single(s[i]) + previous * pair(s[i - 1], s[i])) % MOD;
    previous = current;
    current = next;
  }
  return current;
}
