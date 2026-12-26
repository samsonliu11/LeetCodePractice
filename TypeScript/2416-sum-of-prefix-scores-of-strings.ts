// Time: O(S) for S total characters and a fixed alphabet
// Space: O(S)
// Topic: Counting, Trie
function sumPrefixScores(words: string[]): number[] {
  // Children are kept as sibling lists, which needs far less memory than 26 slots per node.
  const capacity = words.reduce((total, word) => total + word.length, 1);
  const firstChild = new Int32Array(capacity);
  const sibling = new Int32Array(capacity);
  const label = new Uint8Array(capacity);
  const count = new Int32Array(capacity);
  let nodes = 1;
  const find = (node: number, letter: number): number => {
    let child = firstChild[node];
    while (child !== 0 && label[child] !== letter) child = sibling[child];
    return child;
  };
  for (const word of words) {
    let node = 0;
    for (let i = 0; i < word.length; i++) {
      const letter = word.charCodeAt(i);
      let child = find(node, letter);
      if (child === 0) {
        child = nodes++;
        label[child] = letter;
        sibling[child] = firstChild[node];
        firstChild[node] = child;
      }
      count[child]++;
      node = child;
    }
  }
  return words.map((word) => {
    let node = 0;
    let score = 0;
    for (let i = 0; i < word.length; i++) {
      node = find(node, word.charCodeAt(i));
      score += count[node];
    }
    return score;
  });
}
