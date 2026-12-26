// Time: O(k^2 * n * b) for k colors with up to b balls each
// Space: O(k * n)
// Topic: Dynamic Programming, Combinatorics, Probability
function getProbability(balls: number[]): number {
  const half = balls.reduce((a, b) => a + b, 0) / 2;
  const k = balls.length;
  // ways[d][c]: choices of c balls for the first box so far whose number of colors minus that of
  // the second box is d - k. All counts are at most C(48, 24) < 2^53.
  let ways = Array.from({ length: 2 * k + 1 }, () => new Array<number>(half + 1).fill(0));
  ways[k][0] = 1;
  for (const count of balls) {
    const next = ways.map((row) => row.map(() => 0));
    ways.forEach((row, d) =>
      row.forEach((before, chosen) => {
        if (before === 0) return;
        let choose = 1;
        for (let taken = 0; taken <= count && chosen + taken <= half; taken++) {
          const difference = (taken > 0 ? 1 : 0) - (taken < count ? 1 : 0);
          next[d + difference][chosen + taken] += before * choose;
          choose = (choose * (count - taken)) / (taken + 1);
        }
      }),
    );
    ways = next;
  }
  return ways[k][half] / ways.reduce((sum, row) => sum + row[half], 0);
}
