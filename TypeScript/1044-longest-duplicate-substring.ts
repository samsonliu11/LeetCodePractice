// Time: O(n) for a fixed alphabet
// Space: O(n)
// Topic: String, Suffix Automaton
function longestDupSubstring(s: string): string {
  const states = 2 * s.length;
  const next = new Int32Array(states * 26).fill(-1);
  const link = new Int32Array(states).fill(-1);
  const length = new Int32Array(states);
  const end = new Int32Array(states);
  let size = 1;
  let last = 0;
  for (let i = 0; i < s.length; i++) {
    const letter = s.charCodeAt(i) - 97;
    const current = size++;
    length[current] = i + 1;
    end[current] = i + 1;
    let p = last;
    for (; p >= 0 && next[p * 26 + letter] < 0; p = link[p]) next[p * 26 + letter] = current;
    if (p < 0) {
      link[current] = 0;
    } else {
      const q = next[p * 26 + letter];
      if (length[q] === length[p] + 1) {
        link[current] = q;
      } else {
        const clone = size++;
        length[clone] = length[p] + 1;
        end[clone] = end[q];
        link[clone] = link[q];
        next.copyWithin(clone * 26, q * 26, q * 26 + 26);
        for (; p >= 0 && next[p * 26 + letter] === q; p = link[p]) next[p * 26 + letter] = clone;
        link[q] = clone;
        link[current] = clone;
      }
    }
    last = current;
  }

  // A state occurs at least twice exactly when it is the suffix link of another state.
  let best = 0;
  for (let state = 1; state < size; state++) if (length[link[state]] > length[best]) best = link[state];
  return s.slice(end[best] - length[best], end[best]);
}
