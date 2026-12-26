// Time: O(n log n + m log m)
// Space: O(n + m)
// Topic: Binary Search, Greedy, Monotonic Queue
function maxTaskAssign(tasks: number[], workers: number[], pills: number, strength: number): number {
  const easiest = Float64Array.from(tasks).sort();
  const strongest = Float64Array.from(workers).sort().reverse();

  // Decides whether the count strongest workers can finish the count easiest tasks.
  const queue = new Float64Array(workers.length);
  const possible = (count: number): boolean => {
    let left = pills;
    // The queue holds, strongest first, the free workers who could do the current task with a pill.
    let head = 0;
    let tail = 0;
    let next = 0;
    for (let i = count - 1; i >= 0; i--) {
      while (next < count && strongest[next] + strength >= easiest[i]) queue[tail++] = strongest[next++];
      if (head === tail) return false;
      if (queue[head] >= easiest[i]) {
        head++;
      } else {
        // A pill is unavoidable, so it goes to the weakest worker for whom it is enough.
        if (left-- === 0) return false;
        tail--;
      }
    }
    return true;
  };

  let low = 0;
  let high = Math.min(tasks.length, workers.length);
  while (low < high) {
    const middle = (low + high + 1) >> 1;
    if (possible(middle)) low = middle;
    else high = middle - 1;
  }
  return low;
}
