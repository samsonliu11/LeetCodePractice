// Time: O(n * 4^n)
// Space: O(n) excluding the output
// Topic: String, Math, Backtracking
function addOperators(num: string, target: number): string[] {
  const result: string[] = [];
  // product is the signed multiplicative group that ends the expression and is included in value.
  const extend = (start: number, text: string, value: number, product: number): void => {
    if (start === num.length) {
      if (value === target) result.push(text);
      return;
    }
    let operand = 0;
    for (let end = start; end < num.length; end++) {
      if (end > start && num[start] === "0") break;
      operand = operand * 10 + Number(num[end]);
      if (start === 0) {
        extend(end + 1, String(operand), operand, operand);
        continue;
      }
      extend(end + 1, `${text}+${operand}`, value + operand, operand);
      extend(end + 1, `${text}-${operand}`, value - operand, -operand);
      extend(end + 1, `${text}*${operand}`, value - product + product * operand, product * operand);
    }
  };
  extend(0, "", 0, 0);
  return result;
}
