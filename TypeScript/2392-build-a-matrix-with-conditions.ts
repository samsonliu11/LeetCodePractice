// Time: O(k^2 + E)
// Space: O(k + E) excluding the output
// Topic: Graph, Matrix, Topological Sort
function buildMatrix(k: number, rowConditions: number[][], colConditions: number[][]): number[][] {
  // Returns the position of every number, or null for cyclic conditions.
  const positions = (conditions: number[][]): number[] | null => {
    const next: number[][] = Array.from({ length: k + 1 }, () => []);
    const incoming = new Int32Array(k + 1);
    for (const [before, after] of conditions) {
      next[before].push(after);
      incoming[after]++;
    }
    const order: number[] = [];
    for (let value = 1; value <= k; value++) if (incoming[value] === 0) order.push(value);
    const position = new Array<number>(k + 1).fill(0);
    for (let head = 0; head < order.length; head++) {
      position[order[head]] = head;
      for (const after of next[order[head]]) if (--incoming[after] === 0) order.push(after);
    }
    return order.length === k ? position : null;
  };

  const row = positions(rowConditions);
  const column = positions(colConditions);
  if (!row || !column) return [];
  const matrix = Array.from({ length: k }, () => new Array<number>(k).fill(0));
  for (let value = 1; value <= k; value++) matrix[row[value]][column[value]] = value;
  return matrix;
}
