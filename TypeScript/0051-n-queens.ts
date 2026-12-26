// Time: O(n!)
// Space: O(n) besides the output
// Topic: Backtracking, Bitmask
function solveNQueens(n: number): string[][] {
  const boards: string[][] = [];
  const rows: string[] = [];
  // Bits mark attacked columns of the current row; diagonals shift by one per row.
  const place = (cols: number, falling: number, rising: number): void => {
    if (rows.length === n) {
      boards.push([...rows]);
      return;
    }
    for (let free = ~(cols | falling | rising) & ((1 << n) - 1); free > 0; free &= free - 1) {
      const bit = free & -free;
      const col = 31 - Math.clz32(bit);
      rows.push(".".repeat(col) + "Q" + ".".repeat(n - 1 - col));
      place(cols | bit, (falling | bit) << 1, (rising | bit) >> 1);
      rows.pop();
    }
  };
  place(0, 0, 0);
  return boards;
}
