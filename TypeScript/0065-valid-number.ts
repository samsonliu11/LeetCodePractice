// Time: O(n)
// Space: O(1)
// Topic: String, Parsing
function isNumber(s: string): boolean {
  let digits = false;
  let dot = false;
  let exponent = false;
  for (let i = 0; i < s.length; i++) {
    const c = s[i];
    if (c >= "0" && c <= "9") {
      digits = true;
    } else if (c === "+" || c === "-") {
      if (i > 0 && s[i - 1] !== "e" && s[i - 1] !== "E") return false;
    } else if (c === ".") {
      if (dot || exponent) return false;
      dot = true;
    } else if (c === "e" || c === "E") {
      if (exponent || !digits) return false;
      exponent = true;
      // The exponent needs digits of its own.
      digits = false;
    } else {
      return false;
    }
  }
  return digits;
}
