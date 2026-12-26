// Time: O(log n) amortized per push and pop
// Space: O(n)
// Topic: Stack, Heap, Design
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

class DinnerPlates {
  // The last stack is never empty.
  private readonly stacks: number[][] = [];
  // Contains every stack with free space; entries may be outdated or repeated.
  private readonly open = new NumberHeap();

  constructor(private readonly capacity: number) {}

  push(val: number): void {
    while (this.open.size > 0) {
      const stack = this.stacks[this.open.peek()];
      if (stack && stack.length < this.capacity) {
        stack.push(val);
        return;
      }
      this.open.pop();
    }
    this.stacks.push([val]);
    this.open.push(this.stacks.length - 1);
  }

  pop(): number {
    return this.popAtStack(this.stacks.length - 1);
  }

  popAtStack(index: number): number {
    const val = this.stacks[index]?.pop();
    if (val === undefined) return -1;
    this.open.push(index);
    while (this.stacks.length > 0 && this.stacks[this.stacks.length - 1].length === 0) this.stacks.pop();
    return val;
  }
}
