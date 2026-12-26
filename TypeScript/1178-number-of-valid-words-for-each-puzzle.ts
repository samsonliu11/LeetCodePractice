// Time: O(W + 64 * p) for W letters in all words and p puzzles
// Space: O(w) for w words
// Topic: Hash Table, Bitmask
function findNumOfValidWords(words: string[], puzzles: string[]): number[] {
  const maskOf = (text: string): number => {
    let mask = 0;
    for (let i = 0; i < text.length; i++) mask |= 1 << (text.charCodeAt(i) - 97);
    return mask;
  };
  const counts = new Map<number, number>();
  for (const word of words) {
    const mask = maskOf(word);
    counts.set(mask, (counts.get(mask) ?? 0) + 1);
  }
  return puzzles.map((puzzle) => {
    const first = maskOf(puzzle[0]);
    const others = maskOf(puzzle.slice(1));
    let total = counts.get(first) ?? 0;
    for (let subset = others; subset > 0; subset = (subset - 1) & others) total += counts.get(subset | first) ?? 0;
    return total;
  });
}
