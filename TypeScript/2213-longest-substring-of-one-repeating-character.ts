// Time: O(n + k log n)
// Space: O(n)
// Topic: String, Segment Tree
function longestRepeating(s: string, queryCharacters: string, queryIndices: number[]): number[] {
  let size = 1;
  while (size < s.length) size *= 2;
  const chars = new Uint8Array(size);
  // Longest single-letter run at the left end, at the right end and anywhere in each node's block.
  const prefix = new Int32Array(2 * size);
  const suffix = new Int32Array(2 * size);
  const best = new Int32Array(2 * size);
  for (let i = 0; i < s.length; i++) {
    chars[i] = s.charCodeAt(i);
    prefix[size + i] = suffix[size + i] = best[size + i] = 1;
  }

  // half is the block length of the children, middle the first index of the right one.
  const combine = (node: number, half: number, middle: number): void => {
    const [left, right] = [2 * node, 2 * node + 1];
    const joined = chars[middle - 1] === chars[middle];
    prefix[node] = prefix[left] + (joined && prefix[left] === half ? prefix[right] : 0);
    suffix[node] = suffix[right] + (joined && suffix[right] === half ? suffix[left] : 0);
    best[node] = Math.max(best[left], best[right], joined ? suffix[left] + prefix[right] : 0);
  };
  for (let first = size >> 1, half = 1; first > 0; first >>= 1, half *= 2) {
    for (let i = 0; i < first; i++) combine(first + i, half, (2 * i + 1) * half);
  }

  return queryIndices.map((index, i) => {
    chars[index] = queryCharacters.charCodeAt(i);
    for (let node = (size + index) >> 1, half = 1; node > 0; node >>= 1, half *= 2) {
      combine(node, half, Math.floor(index / (2 * half)) * 2 * half + half);
    }
    return best[1];
  });
}
