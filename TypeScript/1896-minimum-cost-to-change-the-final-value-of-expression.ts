// Time: O(n)
// Space: O(n)
// Topic: Dynamic Programming, String, Stack, Parsing
function minOperationsToFlip(expression: string): number {
  // Each open parenthesis suspends the partial result to its left.
  const values: number[] = [];
  const costs: number[] = [];
  const operators: string[] = [];
  let value = 0;
  let cost = 0;
  let operator = "";

  const apply = (rightValue: number, rightCost: number): void => {
    if (operator === "") {
      value = rightValue;
      cost = rightCost;
      return;
    }
    const neutral = operator === "&" ? 1 : 0;
    if (value !== rightValue) {
      // Switching the operator alone changes the outcome of unequal operands.
      cost = 1;
      value = 1 - neutral;
    } else {
      // Equal operands need one flip, plus an operator switch when they are not neutral.
      cost = Math.min(cost, rightCost) + (value === neutral ? 0 : 1);
    }
  };

  for (const c of expression) {
    if (c === "(") {
      values.push(value);
      costs.push(cost);
      operators.push(operator);
      operator = "";
    } else if (c === ")") {
      const [innerValue, innerCost] = [value, cost];
      value = values.pop() ?? 0;
      cost = costs.pop() ?? 0;
      operator = operators.pop() ?? "";
      apply(innerValue, innerCost);
    } else if (c === "&" || c === "|") {
      operator = c;
    } else {
      apply(Number(c), 1);
    }
  }
  return cost;
}
