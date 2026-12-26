// Time: O(log n) expected per operation
// Space: O(n) expected
// Topic: Linked List, Randomized Data Structure
class SkiplistNode {
  readonly next: (SkiplistNode | null)[];

  constructor(readonly value: number, height: number) {
    this.next = new Array<SkiplistNode | null>(height).fill(null);
  }
}

class Skiplist {
  private static readonly LEVELS = 16;
  private readonly head = new SkiplistNode(-1, Skiplist.LEVELS);

  search(target: number): boolean {
    return this.predecessors(target)[0].next[0]?.value === target;
  }

  add(num: number): void {
    let height = 1;
    while (height < Skiplist.LEVELS && Math.random() < 0.5) height++;
    const node = new SkiplistNode(num, height);
    const before = this.predecessors(num);
    for (let level = 0; level < height; level++) {
      node.next[level] = before[level].next[level];
      before[level].next[level] = node;
    }
  }

  erase(num: number): boolean {
    const before = this.predecessors(num);
    const node = before[0].next[0];
    if (node?.value !== num) return false;
    // The first equal node comes directly after its predecessor on every level that it reaches.
    for (let level = 0; level < node.next.length; level++) before[level].next[level] = node.next[level];
    return true;
  }

  // The last node with a smaller value on every level.
  private predecessors(value: number): SkiplistNode[] {
    const before = new Array<SkiplistNode>(Skiplist.LEVELS).fill(this.head);
    let node = this.head;
    for (let level = Skiplist.LEVELS - 1; level >= 0; level--) {
      for (let next = node.next[level]; next && next.value < value; next = node.next[level]) node = next;
      before[level] = node;
    }
    return before;
  }
}
