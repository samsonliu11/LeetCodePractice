// Time: O(log C) per insertion for coordinates up to C, O(1) per count
// Space: O(n log C)
// Topic: Intervals, Segment Tree, Design
class CountIntervals {
  private static readonly LIMIT = 2 ** 30;
  // Sparse segment tree; node 0 stands for a missing child with nothing covered.
  private readonly left = [0, 0];
  private readonly right = [0, 0];
  private readonly covered = [0, 0];

  add(left: number, right: number): void {
    this.cover(1, 0, CountIntervals.LIMIT, left, right + 1);
  }

  count(): number {
    return this.covered[1];
  }

  // Covers the part of [a, b) inside the node's block [from, to).
  private cover(node: number, from: number, to: number, a: number, b: number): void {
    if (this.covered[node] === to - from) return;
    if (a <= from && to <= b) {
      this.covered[node] = to - from;
      return;
    }
    const middle = (from + to) / 2;
    if (a < middle) this.cover((this.left[node] ||= this.create()), from, middle, a, b);
    if (b > middle) this.cover((this.right[node] ||= this.create()), middle, to, a, b);
    this.covered[node] = this.covered[this.left[node]] + this.covered[this.right[node]];
  }

  private create(): number {
    this.left.push(0);
    this.right.push(0);
    return this.covered.push(0) - 1;
  }
}
