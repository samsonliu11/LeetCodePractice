// Time: O(1), at most 9216 expressions
// Space: O(1)
// Topic: Backtracking, Math
function judgePoint24(cards: number[]): boolean {
  // Exact fractions [numerator, denominator]; every operation joins two of the values.
  const reach = (values: number[][]): boolean => {
    if (values.length === 1) return values[0][1] !== 0 && values[0][0] === 24 * values[0][1];
    return values.some(([a, b], i) =>
      values.some(([c, d], j) => {
        if (i === j) return false;
        const rest = values.filter((_, k) => k !== i && k !== j);
        const results = [[a * d - b * c, b * d]];
        if (c !== 0) results.push([a * d, b * c]);
        if (i < j) results.push([a * d + b * c, b * d], [a * c, b * d]);
        return results.some((result) => reach([...rest, result]));
      }),
    );
  };
  return reach(cards.map((card) => [card, 1]));
}
