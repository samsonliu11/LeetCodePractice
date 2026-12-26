// Time: O(n + T log T) for T generated terms, times the term length
// Space: O(T)
// Topic: String, Hash Table, Parsing
type Polynomial = Map<string, number>;

function basicCalculatorIV(expression: string, evalvars: string[], evalints: number[]): string[] {
  const tokens = expression.match(/[a-z]+|\d+|[-+*()]/g) ?? [];
  const values = new Map(evalvars.map((name, i) => [name, evalints[i]]));
  let next = 0;

  // A monomial is keyed by its sorted variables joined with "*"; constants use the empty key.
  const addTerm = (sum: Polynomial, key: string, coefficient: number): void => {
    const total = (sum.get(key) ?? 0) + coefficient;
    if (total === 0) sum.delete(key);
    else sum.set(key, total);
  };

  const multiply = (a: Polynomial, b: Polynomial): Polynomial => {
    const product: Polynomial = new Map();
    for (const [x, p] of a) {
      for (const [y, q] of b) {
        const key = x && y ? [...x.split("*"), ...y.split("*")].sort().join("*") : x || y;
        addTerm(product, key, p * q);
      }
    }
    return product;
  };

  const factor = (): Polynomial => {
    const token = tokens[next++];
    if (token === "(") {
      const inner = sum();
      next++;
      return inner;
    }
    const value = token[0] <= "9" ? Number(token) : values.get(token);
    if (value === undefined) return new Map([[token, 1]]);
    return value === 0 ? new Map() : new Map([["", value]]);
  };

  const term = (): Polynomial => {
    let product = factor();
    while (tokens[next] === "*") {
      next++;
      product = multiply(product, factor());
    }
    return product;
  };

  const sum = (): Polynomial => {
    const total = term();
    while (tokens[next] === "+" || tokens[next] === "-") {
      const sign = tokens[next++] === "+" ? 1 : -1;
      for (const [key, coefficient] of term()) addTerm(total, key, sign * coefficient);
    }
    return total;
  };

  const degree = (key: string): number => (key ? key.split("*").length : 0);
  return [...sum()]
    .map(([key, coefficient]) => ({ key, coefficient, degree: degree(key) }))
    .sort((a, b) => b.degree - a.degree || (a.key < b.key ? -1 : 1))
    .map(({ key, coefficient }) => (key ? `${coefficient}*${key}` : String(coefficient)));
}
