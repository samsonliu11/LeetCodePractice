// Time: O(n)
// Space: O(n)
// Topic: Stack, Hash Table, Expression Parsing
function evaluate(expression: string): number {
  const tokens = expression.match(/[()]|[^\s()]+/g) ?? [];
  // Every variable keeps its bindings from the outermost to the innermost scope.
  const bindings = new Map<string, number[]>();
  let next = 0;

  const read = (): number => {
    const token = tokens[next++];
    if (token !== "(") {
      if (token[0] === "-" || token[0] <= "9") return Number(token);
      return bindings.get(token)?.at(-1) ?? 0;
    }
    const operator = tokens[next++];
    let value: number;
    if (operator === "let") {
      const scope: number[][] = [];
      while (tokens[next] !== "(" && tokens[next + 1] !== ")") {
        const name = tokens[next++];
        const assigned = read();
        const stack = bindings.get(name) ?? [];
        bindings.set(name, stack);
        stack.push(assigned);
        scope.push(stack);
      }
      value = read();
      for (const stack of scope) stack.pop();
    } else {
      const left = read();
      const right = read();
      value = operator === "add" ? left + right : Math.imul(left, right);
    }
    next++;
    return value;
  };
  return read();
}
