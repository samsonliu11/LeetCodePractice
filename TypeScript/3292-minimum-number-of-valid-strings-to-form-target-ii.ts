// Time: O(S + n) for S total word characters and a fixed alphabet
// Space: O(S + n)
// Topic: Greedy, String Matching, Aho-Corasick
function minValidStrings(words: string[], target: string): number {
  const capacity = words.reduce((total, word) => total + word.length, 1);
  const next = new Int32Array(capacity * 26);
  const depth = new Int32Array(capacity);
  let nodes = 1;
  for (const word of words) {
    let node = 0;
    for (let i = 0; i < word.length; i++) {
      const edge = node * 26 + word.charCodeAt(i) - 97;
      if (next[edge] === 0) {
        depth[nodes] = i + 1;
        next[edge] = nodes++;
      }
      node = next[edge];
    }
  }

  const failure = new Int32Array(nodes);
  const queue = new Int32Array(nodes);
  let tail = 1;
  for (let head = 0; head < tail; head++) {
    const node = queue[head];
    for (let letter = 0; letter < 26; letter++) {
      const child = next[node * 26 + letter];
      const jump = node === 0 ? 0 : next[failure[node] * 26 + letter];
      if (child === 0) {
        next[node * 26 + letter] = jump;
      } else {
        failure[child] = jump;
        queue[tail++] = child;
      }
    }
  }

  // Shortening the last piece keeps it valid, so counts never decrease and the longest match is optimal.
  const count = new Int32Array(target.length + 1);
  let state = 0;
  for (let end = 1; end <= target.length; end++) {
    state = next[state * 26 + target.charCodeAt(end - 1) - 97];
    if (state === 0) return -1;
    count[end] = count[end - depth[state]] + 1;
  }
  return count[target.length];
}
