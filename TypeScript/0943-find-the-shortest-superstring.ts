// Time: O(n^2 * (2^n + L^2)) for words up to length L
// Space: O(n * 2^n)
// Topic: Dynamic Programming, Bitmask, String
function shortestSuperstring(words: string[]): string {
  const n = words.length;
  const overlap = words.map((a) =>
    words.map((b) => {
      let shared = Math.min(a.length, b.length) - 1;
      while (shared > 0 && !a.endsWith(b.slice(0, shared))) shared--;
      return shared;
    }),
  );

  // saved[mask * n + first] is the largest total overlap when the words of mask come in an order
  // that starts with first; after[...] is the second word of that order.
  const saved = new Int32Array(n << n).fill(-1);
  const after = new Int8Array(n << n).fill(-1);
  for (let mask = 1; mask < 1 << n; mask++) {
    for (let first = 0; first < n; first++) {
      if (!((mask >> first) & 1)) continue;
      const rest = mask ^ (1 << first);
      const state = mask * n + first;
      if (rest === 0) saved[state] = 0;
      for (let second = 0; second < n; second++) {
        if (!((rest >> second) & 1)) continue;
        const total = overlap[first][second] + saved[rest * n + second];
        if (total > saved[state]) {
          saved[state] = total;
          after[state] = second;
        }
      }
    }
  }

  let mask = (1 << n) - 1;
  let word = 0;
  for (let first = 1; first < n; first++) if (saved[mask * n + first] > saved[mask * n + word]) word = first;
  let result = words[word];
  for (let next = after[mask * n + word]; next >= 0; next = after[mask * n + word]) {
    result += words[next].slice(overlap[word][next]);
    mask ^= 1 << word;
    word = next;
  }
  return result;
}
