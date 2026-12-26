// Time: O(n)
// Space: O(n)
// Topic: String, Stack, Parsing
function parseBoolExpr(expression: string): boolean {
  const operators: string[] = [];
  // Bit 0 records a false operand and bit 1 a true operand of each open operator.
  const seen: number[] = [0];
  for (const c of expression) {
    let value: boolean;
    if (c === "t" || c === "f") {
      value = c === "t";
    } else if (c === ")") {
      const operands = seen.pop() ?? 0;
      const operator = operators.pop();
      value = operator === "|" ? (operands & 2) !== 0 : operator === "&" ? (operands & 1) === 0 : operands === 1;
    } else {
      if (c === "(") seen.push(0);
      else if (c !== ",") operators.push(c);
      continue;
    }
    seen[seen.length - 1] |= value ? 2 : 1;
  }
  return seen[0] === 2;
}
