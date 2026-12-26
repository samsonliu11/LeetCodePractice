// Time: O(log n) per query, O(n) per update
// Space: O(n)
// Topic: Intervals, Binary Search, Design
class RangeModule {
  // Alternating starts and ends of the tracked intervals, strictly increasing.
  private readonly bounds: number[] = [];

  addRange(left: number, right: number): void {
    this.assign(left, right, 0);
  }

  queryRange(left: number, right: number): boolean {
    const i = this.firstAtLeast(left + 1);
    return i % 2 === 1 && this.bounds[i] >= right;
  }

  removeRange(left: number, right: number): void {
    this.assign(left, right, 1);
  }

  // An end of the range becomes a bound when the state outside it differs from the new state.
  private assign(left: number, right: number, parity: number): void {
    const from = this.firstAtLeast(left);
    const to = this.firstAtLeast(right + 1);
    const added: number[] = [];
    if (from % 2 === parity) added.push(left);
    if (to % 2 === parity) added.push(right);
    this.bounds.splice(from, to - from, ...added);
  }

  private firstAtLeast(value: number): number {
    let low = 0;
    let high = this.bounds.length;
    while (low < high) {
      const middle = (low + high) >> 1;
      if (this.bounds[middle] < value) low = middle + 1;
      else high = middle;
    }
    return low;
  }
}
