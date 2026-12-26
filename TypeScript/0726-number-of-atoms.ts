// Time: O(n + u log u) for u distinct atoms
// Space: O(n)
// Topic: Stack, Hash Table, Parsing
function countOfAtoms(formula: string): string {
  const tokens = formula.match(/[A-Z][a-z]*|\d+|[()]/g) ?? [];
  const counts = new Map<string, number>();
  // Scanning right to left makes every multiplier known before the group it applies to.
  const factors = [1];
  let count = 1;
  for (let i = tokens.length - 1; i >= 0; i--) {
    const token = tokens[i];
    if (token === "(") {
      factors.pop();
    } else if (token === ")") {
      factors.push(factors[factors.length - 1] * count);
      count = 1;
    } else if (token[0] <= "9") {
      count = Number(token);
    } else {
      counts.set(token, (counts.get(token) ?? 0) + factors[factors.length - 1] * count);
      count = 1;
    }
  }
  return [...counts.keys()]
    .sort()
    .map((atom) => (counts.get(atom) === 1 ? atom : `${atom}${counts.get(atom)}`))
    .join("");
}
