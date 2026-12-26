// Time: O(log n) per insertion, O(1) per median
// Space: O(n)
// Topic: Heap, Data Stream
class NumberHeap {
  private readonly items: number[] = [];

  get size(): number {
    return this.items.length;
  }

  peek(): number {
    return this.items[0];
  }

  push(value: number): void {
    const items = this.items;
    let i = items.length;
    items.push(value);
    while (i > 0) {
      const parent = (i - 1) >> 1;
      if (items[parent] <= value) break;
      items[i] = items[parent];
      i = parent;
    }
    items[i] = value;
  }

  pop(): number {
    const items = this.items;
    const top = items[0];
    const value = items.pop() ?? 0;
    if (items.length === 0) return top;
    let i = 0;
    for (let child = 1; child < items.length; child = 2 * i + 1) {
      if (child + 1 < items.length && items[child + 1] < items[child]) child++;
      if (items[child] >= value) break;
      items[i] = items[child];
      i = child;
    }
    items[i] = value;
    return top;
  }
}

class MedianFinder {
  // lower keeps the smaller half negated, so its top is the largest of them.
  private readonly lower = new NumberHeap();
  private readonly upper = new NumberHeap();

  addNum(num: number): void {
    this.lower.push(-num);
    this.upper.push(-this.lower.pop());
    if (this.upper.size > this.lower.size) this.lower.push(-this.upper.pop());
  }

  findMedian(): number {
    if (this.lower.size > this.upper.size) return -this.lower.peek();
    return (this.upper.peek() - this.lower.peek()) / 2;
  }
}
