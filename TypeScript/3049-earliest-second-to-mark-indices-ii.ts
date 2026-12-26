// Time: O(n + m log^2 m)
// Space: O(n + m)
// Topic: Binary Search, Greedy, Heap
class NumberHeap {
  private readonly items: number[] = [];

  get size(): number {
    return this.items.length;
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

function earliestSecondToMarkIndices(nums: number[], changeIndices: number[]): number {
  const n = nums.length;
  const first = new Array<number>(n).fill(-1);
  changeIndices.forEach((index, second) => {
    if (first[index - 1] < 0) first[index - 1] = second;
  });
  // Resetting helps only values above 1 and is best done at the first opportunity.
  const gain = changeIndices.map((index, second) => (first[index - 1] === second ? Math.max(0, nums[index - 1] - 1) : 0));
  const work = nums.reduce((sum, value) => sum + value + 1, 0);

  const enough = (seconds: number): boolean => {
    // Any suffix of the timeline must have room for its resets and as many marks after them.
    const resets = new NumberHeap();
    let saved = 0;
    for (let second = seconds - 1; second >= 0; second--) {
      if (gain[second] === 0) continue;
      saved += gain[second];
      resets.push(gain[second]);
      if (2 * resets.size > seconds - second) saved -= resets.pop();
    }
    return work - saved <= seconds;
  };

  let low = n;
  let high = changeIndices.length + 1;
  while (low < high) {
    const middle = (low + high) >> 1;
    if (enough(middle)) high = middle;
    else low = middle + 1;
  }
  return low > changeIndices.length ? -1 : low;
}
