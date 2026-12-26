// Time: O(n * sqrt(S)) for S total word characters and a fixed alphabet
// Space: O(n + S)
// Topic: Dynamic Programming, String, Aho-Corasick
function minimumCost(target: string, words: string[], costs: number[]): number {
  const capacity = words.reduce((total, word) => total + word.length, 1);
  const next = new Int32Array(capacity * 26);
  const depth = new Int32Array(capacity);
  const price = new Int32Array(capacity);
  let nodes = 1;
  words.forEach((word, index) => {
    let node = 0;
    for (let i = 0; i < word.length; i++) {
      const edge = node * 26 + word.charCodeAt(i) - 97;
      if (next[edge] === 0) {
        depth[nodes] = i + 1;
        next[edge] = nodes++;
      }
      node = next[edge];
    }
    if (price[node] === 0 || costs[index] < price[node]) price[node] = costs[index];
  });

  const failure = new Int32Array(nodes);
  // word[v] is v itself or its longest proper suffix that is a complete word, 0 if there is none.
  const word = new Int32Array(nodes);
  const queue = new Int32Array(nodes);
  let tail = 1;
  for (let head = 0; head < tail; head++) {
    const node = queue[head];
    word[node] = price[node] > 0 ? node : word[failure[node]];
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

  const best = new Float64Array(target.length + 1).fill(Infinity);
  best[0] = 0;
  let state = 0;
  for (let end = 1; end <= target.length; end++) {
    state = next[state * 26 + target.charCodeAt(end - 1) - 97];
    // Matches ending here have distinct lengths, hence at most O(sqrt(S)) of them.
    for (let match = word[state]; match !== 0; match = word[failure[match]]) {
      const cost = best[end - depth[match]] + price[match];
      if (cost < best[end]) best[end] = cost;
    }
  }
  return best[target.length] === Infinity ? -1 : best[target.length];
}
