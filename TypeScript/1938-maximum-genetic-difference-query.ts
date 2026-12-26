// Time: O((n + q) * B) for B = 18 bits
// Space: O(n * B + q)
// Topic: Tree, Bit Manipulation, Depth-First Search, Trie
function maxGeneticDifference(parents: number[], queries: number[][]): number[] {
  const BITS = 18;
  const n = parents.length;
  const firstChild = new Int32Array(n).fill(-1);
  const sibling = new Int32Array(n).fill(-1);
  let node = -1;
  parents.forEach((parent, child) => {
    if (parent < 0) {
      node = child;
      return;
    }
    sibling[child] = firstChild[parent];
    firstChild[parent] = child;
  });
  const asked: number[][] = Array.from({ length: n }, () => []);
  queries.forEach(([at], i) => asked[at].push(i));

  // The trie holds the current root path; count is the number of values below a trie node.
  const child = new Int32Array(2 * (n * BITS + 1));
  const count = new Int32Array(n * BITS + 1);
  let size = 1;
  const update = (value: number, change: number): void => {
    let at = 0;
    for (let bit = BITS - 1; bit >= 0; bit--) {
      const edge = 2 * at + ((value >> bit) & 1);
      if (child[edge] === 0) child[edge] = size++;
      at = child[edge];
      count[at] += change;
    }
  };
  const farthest = (value: number): number => {
    let at = 0;
    let difference = 0;
    for (let bit = BITS - 1; bit >= 0; bit--) {
      const own = (value >> bit) & 1;
      const opposite = child[2 * at + 1 - own];
      if (opposite !== 0 && count[opposite] > 0) {
        difference |= 1 << bit;
        at = opposite;
      } else {
        at = child[2 * at + own];
      }
    }
    return difference;
  };

  const answer = new Array<number>(queries.length).fill(0);
  while (node >= 0) {
    update(node, 1);
    for (const i of asked[node]) answer[i] = farthest(queries[i][1]);
    let next = firstChild[node];
    // Leaves the finished nodes until one of them has another sibling.
    while (node >= 0 && next < 0) {
      update(node, -1);
      next = sibling[node];
      node = parents[node];
    }
    node = next;
  }
  return answer;
}
