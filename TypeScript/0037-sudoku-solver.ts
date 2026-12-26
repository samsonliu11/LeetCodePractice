// Time: O(9^e) worst case for e empty cells
// Space: O(e)
// Topic: Backtracking, Bitmask, Matrix
function solveSudoku(board: string[][]): void {
  // One bit per digit that is still free in each row, column and box.
  const rows = new Array<number>(9).fill(511);
  const cols = new Array<number>(9).fill(511);
  const boxes = new Array<number>(9).fill(511);
  const empty: number[][] = [];
  const toggle = (row: number, col: number, bit: number): void => {
    rows[row] ^= bit;
    cols[col] ^= bit;
    boxes[Math.floor(row / 3) * 3 + Math.floor(col / 3)] ^= bit;
  };
  board.forEach((line, row) =>
    line.forEach((cell, col) => {
      if (cell === ".") empty.push([row, col]);
      else toggle(row, col, 1 << (Number(cell) - 1));
    }),
  );

  const bitCount = (mask: number): number => (mask === 0 ? 0 : 1 + bitCount(mask & (mask - 1)));
  const solve = (filled: number): boolean => {
    if (filled === empty.length) return true;
    // Continue with the most constrained cell.
    let fewest = 10;
    let choices = 0;
    let at = filled;
    for (let i = filled; i < empty.length && fewest > 1; i++) {
      const [row, col] = empty[i];
      const mask = rows[row] & cols[col] & boxes[Math.floor(row / 3) * 3 + Math.floor(col / 3)];
      const count = bitCount(mask);
      if (count < fewest) [fewest, choices, at] = [count, mask, i];
    }
    [empty[filled], empty[at]] = [empty[at], empty[filled]];
    const [row, col] = empty[filled];
    for (; choices > 0; choices &= choices - 1) {
      const bit = choices & -choices;
      toggle(row, col, bit);
      if (solve(filled + 1)) {
        board[row][col] = String(32 - Math.clz32(bit));
        return true;
      }
      toggle(row, col, bit);
    }
    return false;
  };
  solve(0);
}
