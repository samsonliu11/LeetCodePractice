import test from "node:test";

import { Random, equal, ok, range, sorted, within } from "./helpers.js";
import { solveSudoku } from "./solution.js";

const solution = "534678912672195348198342567859761423426853791713924856961537284287419635345286179";

function solved(cells: string): string {
  const board = range(9).map((row) => [...cells.slice(9 * row, 9 * row + 9)]);
  solveSudoku(board);
  return board.flat().join("");
}

function valid(cells: string): boolean {
  const units = range(9).flatMap((i) => [
    range(9).map((j) => cells[9 * i + j]),
    range(9).map((j) => cells[9 * j + i]),
    range(9).map((j) => cells[9 * (3 * Math.floor(i / 3) + Math.floor(j / 3)) + 3 * (i % 3) + (j % 3)]),
  ]);
  return units.every((unit) => sorted(unit).join("") === "123456789");
}

test("example", () => {
  equal(solved("53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79"), solution);
});

test("random symmetries of the example", () => {
  const r = new Random();
  const clues = "53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79";
  for (let round = 0; round < 100; round++) {
    const digits = r.shuffle([..."123456789"]);
    const lines = (): number[] => r.shuffle(range(3)).flatMap((band) => r.shuffle(range(3)).map((line) => 3 * band + line));
    const [rows, cols, flip] = [lines(), lines(), r.bool()];
    const move = (cells: string): string =>
      range(81)
        .map((i) => cells[flip ? 9 * cols[i % 9] + rows[Math.floor(i / 9)] : 9 * rows[Math.floor(i / 9)] + cols[i % 9]])
        .map((cell) => (cell === "." ? cell : digits[Number(cell) - 1]))
        .join("");
    equal(solved(move(clues)), move(solution));
  }
});

test("sparse puzzles", () => {
  const puzzles = [
    ".......1.4.........2...........5.4.7..8...3....1.9....3..4..2...5.1........8.6...",
    "..............3.85..1.2.......5.7.....4...1...9.......5......73..2.1........4...9",
  ];
  for (const puzzle of puzzles) {
    const cells = within(2000, () => solved(puzzle));
    ok(valid(cells) && [...puzzle].every((cell, i) => cell === "." || cell === cells[i]), cells);
  }
  equal(solved(solution), solution);
});
