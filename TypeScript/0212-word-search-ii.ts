// Time: O(S + m * n * 3^L) for S total word characters and maximum length L
// Space: O(S)
// Topic: Backtracking, Trie
function findWords(board: string[][], words: string[]): string[] {
  const capacity = words.reduce((total, word) => total + word.length, 1);
  const child = new Int32Array(capacity * 26);
  // remaining[v] counts the words below v that were not found yet.
  const remaining = new Int32Array(capacity);
  const wordAt = new Int32Array(capacity).fill(-1);
  let nodes = 1;
  words.forEach((word, index) => {
    let node = 0;
    for (let i = 0; i < word.length; i++) {
      const edge = node * 26 + word.charCodeAt(i) - 97;
      if (child[edge] === 0) child[edge] = nodes++;
      node = child[edge];
      remaining[node]++;
    }
    wordAt[node] = index;
  });

  // A border of blocked cells replaces the bounds checks.
  const width = board[0].length + 2;
  const cells = new Int8Array(width * (board.length + 2)).fill(-1);
  board.forEach((row, i) => row.forEach((c, j) => (cells[(i + 1) * width + j + 1] = c.charCodeAt(0) - 97)));

  const found: string[] = [];
  // Returns how many new words were completed below this step.
  const visit = (cell: number, parent: number): number => {
    const letter = cells[cell];
    if (letter < 0) return 0;
    const node = child[parent * 26 + letter];
    if (node === 0 || remaining[node] === 0) return 0;
    let completed = 0;
    if (wordAt[node] >= 0) {
      found.push(words[wordAt[node]]);
      wordAt[node] = -1;
      completed = 1;
    }
    cells[cell] = -1;
    completed += visit(cell - 1, node) + visit(cell + 1, node) + visit(cell - width, node) + visit(cell + width, node);
    cells[cell] = letter;
    remaining[node] -= completed;
    return completed;
  };
  for (let cell = 0; cell < cells.length; cell++) visit(cell, 0);
  return found;
}
