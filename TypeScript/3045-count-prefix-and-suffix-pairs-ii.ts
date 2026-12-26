// Time: O(S) expected for S total characters
// Space: O(S)
// Topic: String, Hash Table, Trie
function countPrefixSuffixPairs(words: string[]): number {
  // An edge pairs the i-th character from the front with the i-th from the back.
  const edges = new Map<number, number>();
  const ending = [0];
  let pairs = 0;
  for (const word of words) {
    let node = 0;
    for (let i = 0, j = word.length - 1; j >= 0; i++, j--) {
      const edge = (node * 26 + word.charCodeAt(i) - 97) * 26 + word.charCodeAt(j) - 97;
      let child = edges.get(edge);
      if (child === undefined) {
        child = ending.length;
        ending.push(0);
        edges.set(edge, child);
      }
      node = child;
      pairs += ending[node];
    }
    ending[node]++;
  }
  return pairs;
}
