// Time: O(n * 2^p) for p parentheses
// Space: O(n) excluding the output
// Topic: String, Backtracking
function removeInvalidParentheses(s: string): string[] {
  let extraOpen = 0;
  let extraClose = 0;
  for (const c of s) {
    if (c === "(") extraOpen++;
    else if (c === ")" && extraOpen > 0) extraOpen--;
    else if (c === ")") extraClose++;
  }

  const result: string[] = [];
  const kept: string[] = [];
  const visit = (i: number, balance: number, dropOpen: number, dropClose: number): void => {
    if (i === s.length) {
      if (balance === 0 && dropOpen === 0 && dropClose === 0) result.push(kept.join(""));
      return;
    }
    const c = s[i];
    // Dropping a parenthesis equal to the last kept one would repeat an answer that kept this one.
    if (kept[kept.length - 1] !== c) {
      if (c === "(" && dropOpen > 0) visit(i + 1, balance, dropOpen - 1, dropClose);
      if (c === ")" && dropClose > 0) visit(i + 1, balance, dropOpen, dropClose - 1);
    }
    const next = balance + (c === "(" ? 1 : c === ")" ? -1 : 0);
    if (next < 0) return;
    kept.push(c);
    visit(i + 1, next, dropOpen, dropClose);
    kept.pop();
  };
  visit(0, 0, extraOpen, extraClose);
  return result;
}
