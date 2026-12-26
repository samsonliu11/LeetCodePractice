// Time: O(L * (n + k)) for k words of length L
// Space: O(n + L * k)
// Topic: Hash Table, Sliding Window
function findSubstring(s: string, words: string[]): number[] {
  const size = words[0].length;
  const ids = new Map<string, number>();
  const need: number[] = [];
  for (const word of words) {
    const id = ids.get(word) ?? need.length;
    if (id === need.length) {
      ids.set(word, id);
      need.push(0);
    }
    need[id]++;
  }

  const result: number[] = [];
  for (let offset = 0; offset < size; offset++) {
    const have = new Array<number>(need.length).fill(0);
    const window: number[] = [];
    let start = 0;
    for (let i = offset; i + size <= s.length; i += size) {
      const id = ids.get(s.slice(i, i + size)) ?? -1;
      window.push(id);
      if (id < 0) {
        while (start < window.length - 1) have[window[start++]]--;
        start++;
        continue;
      }
      have[id]++;
      while (have[id] > need[id]) have[window[start++]]--;
      // No word is in excess, so a full-length window uses every word exactly.
      if (window.length - start === words.length) {
        result.push(offset + start * size);
        have[window[start++]]--;
      }
    }
  }
  return result;
}
