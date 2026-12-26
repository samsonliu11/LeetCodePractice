// Time: O(W * n + U log U) for W word combinations and U distinct words
// Space: O(W * n)
// Topic: String, Recursion, Parsing
function braceExpansionII(expression: string): string[] {
  let next = 0;

  const product = (): Set<string> => {
    let words = new Set([""]);
    while (next < expression.length && expression[next] !== "," && expression[next] !== "}") {
      const factor = expression[next] === "{" ? union() : new Set([expression[next++]]);
      const joined = new Set<string>();
      for (const head of words) for (const tail of factor) joined.add(head + tail);
      words = joined;
    }
    return words;
  };

  const union = (): Set<string> => {
    const words = new Set<string>();
    // Skips the opening brace first and every comma afterwards.
    do {
      next++;
      for (const word of product()) words.add(word);
    } while (expression[next] === ",");
    next++;
    return words;
  };

  return [...product()].sort();
}
