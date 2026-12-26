// Time: O(n)
// Space: O(n)
// Topic: Stack, Expression Parsing
function calculate(s: string): number {
  // signs holds the effective sign of every open parenthesis.
  const signs = [1];
  let sign = 1;
  let total = 0;
  for (let i = 0; i < s.length; i++) {
    const c = s[i];
    if (c === "(") {
      signs.push(sign);
    } else if (c === ")") {
      signs.pop();
    } else if (c === "+" || c === "-") {
      sign = c === "+" ? signs[signs.length - 1] : -signs[signs.length - 1];
    } else if (c !== " ") {
      let value = s.charCodeAt(i) - 48;
      while (i + 1 < s.length && s[i + 1] >= "0" && s[i + 1] <= "9") {
        value = value * 10 + s.charCodeAt(++i) - 48;
      }
      total += sign * value;
    }
  }
  return total;
}
