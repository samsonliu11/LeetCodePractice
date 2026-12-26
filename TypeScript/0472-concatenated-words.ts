// Time: O(S * L^2) for total length S and maximum length L
// Space: O(S)
// Topic: Dynamic Programming, String, Hash Table
function findAllConcatenatedWordsInADict(words: string[]): string[] {
  const dictionary = new Set(words);
  const longest = words.reduce((length, word) => Math.max(length, word.length), 0);
  const reachable = new Uint8Array(longest + 1);
  return words.filter((word) => {
    reachable.fill(0);
    reachable[0] = 1;
    for (let end = 1; end <= word.length; end++) {
      // The complete word may not count as its own single part.
      for (let start = end === word.length ? 1 : 0; start < end; start++) {
        if (reachable[start] && dictionary.has(word.slice(start, end))) {
          reachable[end] = 1;
          break;
        }
      }
    }
    return reachable[word.length] === 1;
  });
}
