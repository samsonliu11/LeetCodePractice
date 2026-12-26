// Time: O(m * n * 2^k) for k keys
// Space: O(m * n * 2^k)
// Topic: Breadth-First Search, Bitmask, Matrix
function shortestPathAllKeys(grid: string[]): number {
  const width = grid[0].length + 1;
  // One string with walls between and around the rows, so moves need no range checks.
  const cells = "#".repeat(width) + grid.map((row) => row + "#").join("") + "#".repeat(width);
  const keys = cells.replace(/[^a-z]/g, "").length;
  const all = (1 << keys) - 1;
  const seen = new Uint8Array(cells.length << keys);
  const start = cells.indexOf("@") << keys;
  seen[start] = 1;
  let layer = [start];
  for (let moves = 0; layer.length > 0; moves++) {
    const next: number[] = [];
    for (const state of layer) {
      const held = state & all;
      if (held === all) return moves;
      for (const step of [1, -1, width, -width]) {
        const at = (state >> keys) + step;
        const cell = cells[at];
        const letter = cell.toLowerCase().charCodeAt(0) - 97;
        let after = held;
        if (cell === "#") continue;
        if (cell >= "a" && cell <= "z") after |= 1 << letter;
        else if (cell >= "A" && cell <= "Z" && !((held >> letter) & 1)) continue;
        const to = (at << keys) | after;
        if (seen[to]) continue;
        seen[to] = 1;
        next.push(to);
      }
    }
    layer = next;
  }
  return -1;
}
