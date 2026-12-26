// Time: O(n log n) to build, O(log k) per query
// Space: O(n log n)
// Topic: Tree, Design, Binary Lifting
class TreeAncestor {
  // jumps[b][v] is the ancestor 2^b levels above v, or -1.
  private readonly jumps: Int32Array[];

  constructor(n: number, parent: number[]) {
    this.jumps = [Int32Array.from(parent)];
    for (let reach = 2; reach <= n; reach *= 2) {
      const half = this.jumps[this.jumps.length - 1];
      this.jumps.push(half.map((middle) => (middle < 0 ? -1 : half[middle])));
    }
  }

  getKthAncestor(node: number, k: number): number {
    for (let bit = 0; k > 0 && node >= 0; bit++, k >>= 1) if (k & 1) node = this.jumps[bit][node];
    return node;
  }
}
