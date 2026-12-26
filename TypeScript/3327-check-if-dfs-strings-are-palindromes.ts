// Time: O(n)
// Space: O(n)
// Topic: String, Tree, Depth-First Search, Palindrome
function findAnswer(parent: number[], s: string): boolean[] {
  const n = parent.length;
  const firstChild = new Int32Array(n).fill(-1);
  const sibling = new Int32Array(n).fill(-1);
  // Prepending in decreasing order leaves the children of every node sorted increasingly.
  for (let node = n - 1; node > 0; node--) {
    sibling[node] = firstChild[parent[node]];
    firstChild[parent[node]] = node;
  }

  // The string of a node is the block of the postorder text that its subtree occupies.
  const text = new Uint8Array(n);
  const start = new Int32Array(n);
  const end = new Int32Array(n);
  let length = 0;
  for (let node = 0; node >= 0; ) {
    start[node] = length;
    if (firstChild[node] >= 0) {
      node = firstChild[node];
      continue;
    }
    for (;;) {
      text[length++] = s.charCodeAt(node);
      end[node] = length;
      if (node === 0 || sibling[node] >= 0) break;
      node = parent[node];
    }
    node = node === 0 ? -1 : sibling[node];
  }

  // Manacher over the text with gaps: center a + b belongs to the block from a to b.
  const radius = new Int32Array(2 * n + 1);
  let center = 0;
  let right = 0;
  for (let c = 0; c <= 2 * n; c++) {
    let r = c < right ? Math.min(right - c, radius[2 * center - c]) : 0;
    while (c - r > 0 && c + r < 2 * n && ((c + r) % 2 === 1 || text[(c - r) / 2 - 1] === text[(c + r) / 2])) r++;
    radius[c] = r;
    if (c + r > right) {
      center = c;
      right = c + r;
    }
  }
  return Array.from(start, (a, node) => radius[a + end[node]] >= end[node] - a);
}
