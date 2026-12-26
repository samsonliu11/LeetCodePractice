// Time: O((n + k) log k)
// Space: O(k)
// Topic: Heap, Simulation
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

function findCrossingTime(n: number, k: number, time: number[][]): number {
  // Position in this order is a worker's priority: the least efficient worker comes first.
  const workers = time
    .map(([right, pick, left, put], i) => ({ right, pick, left, put, i }))
    .sort((a, b) => b.left + b.right - (a.left + a.right) || b.i - a.i);
  const waitingLeft = new NumberHeap();
  const waitingRight = new NumberHeap();
  // Workers handling a box, keyed by k * (time when done) + priority.
  const putting = new NumberHeap();
  const picking = new NumberHeap();
  for (let worker = 0; worker < k; worker++) waitingLeft.push(worker);

  let now = 0;
  const arrive = (from: NumberHeap, to: NumberHeap): void => {
    while (from.size > 0 && Math.floor(from.peek() / k) <= now) to.push(from.pop() % k);
  };
  for (let toSend = n, toReturn = n; toReturn > 0; ) {
    arrive(putting, waitingLeft);
    arrive(picking, waitingRight);
    if (waitingRight.size > 0) {
      const worker = waitingRight.pop();
      now += workers[worker].left;
      putting.push((now + workers[worker].put) * k + worker);
      toReturn--;
    } else if (toSend > 0 && waitingLeft.size > 0) {
      const worker = waitingLeft.pop();
      now += workers[worker].right;
      picking.push((now + workers[worker].pick) * k + worker);
      toSend--;
    } else {
      // The bridge stays idle until someone who may cross is ready.
      let next = picking.size > 0 ? picking.peek() : Infinity;
      if (toSend > 0 && putting.size > 0) next = Math.min(next, putting.peek());
      now = Math.floor(next / k);
    }
  }
  return now;
}
