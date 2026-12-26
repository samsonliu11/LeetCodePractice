// Time: O(10!) worst case, pruned column by column
// Space: O(L) for L characters in total
// Topic: Backtracking, Math
function isSolvable(words: string[], result: string): boolean {
  if (words.some((word) => word.length > result.length)) return false;
  const digits = new Map<string, number>();
  const used = new Array<boolean>(10).fill(false);
  const leading = new Set([...words, result].filter((word) => word.length > 1).map((word) => word[0]));

  const assign = (letter: string, digit: number, proceed: () => boolean): boolean => {
    if (used[digit] || (digit === 0 && leading.has(letter))) return false;
    used[digit] = true;
    digits.set(letter, digit);
    const solved = proceed();
    used[digit] = false;
    digits.delete(letter);
    return solved;
  };
  // Adds the letters of one column after the other, from the units on, with the carry in sum.
  const solve = (column: number, row: number, sum: number): boolean => {
    if (column === result.length) return sum === 0;
    if (row === words.length) {
      const letter = result[result.length - 1 - column];
      const proceed = (): boolean => solve(column + 1, 0, Math.floor(sum / 10));
      const known = digits.get(letter);
      return known === undefined ? assign(letter, sum % 10, proceed) : known === sum % 10 && proceed();
    }
    const word = words[row];
    if (column >= word.length) return solve(column, row + 1, sum);
    const letter = word[word.length - 1 - column];
    const known = digits.get(letter);
    if (known !== undefined) return solve(column, row + 1, sum + known);
    return used.some((_, digit) => assign(letter, digit, () => solve(column, row + 1, sum + digit)));
  };
  return solve(0, 0, 0);
}
