// Time: O(n log n)
// Space: O(n)
// Topic: Hash Table, Sliding Window, Fenwick Tree, Offline Queries
function findXSum(nums: number[], k: number, x: number): number[] {
  const n = nums.length;
  const ids = new Map<number, number>();
  const values: number[] = [];
  const occurrences: number[] = [];
  const idAt = nums.map((value) => {
    const id = ids.get(value) ?? values.length;
    if (id === values.length) {
      ids.set(value, id);
      values.push(value);
      occurrences.push(0);
    }
    occurrences[id]++;
    return id;
  });

  // Only n pairs (value, count) can ever occur, so their preference order is computed up front.
  const base = new Int32Array(values.length + 1);
  occurrences.forEach((count, id) => (base[id + 1] = base[id] + count));
  const owner = new Int32Array(n);
  values.forEach((_, id) => owner.fill(id, base[id], base[id + 1]));
  const countOf = (pair: number): number => pair - base[owner[pair]] + 1;
  const order = Int32Array.from({ length: n }, (_, pair) => pair).sort(
    (a, b) => countOf(b) - countOf(a) || values[owner[b]] - values[owner[a]],
  );
  const rank = new Int32Array(n);
  order.forEach((pair, i) => (rank[pair] = i + 1));

  const present = new Int32Array(n + 1);
  const sums = new Float64Array(n + 1);
  const toggle = (id: number, count: number, sign: number): void => {
    if (count === 0) return;
    for (let i = rank[base[id] + count - 1]; i <= n; i += i & -i) {
      present[i] += sign;
      sums[i] += sign * count * values[id];
    }
  };
  let top = 1;
  while (2 * top <= n) top *= 2;
  const bestSum = (): number => {
    let position = 0;
    let total = 0;
    for (let step = top, left = x; step > 0; step >>= 1) {
      if (position + step <= n && present[position + step] <= left) {
        position += step;
        left -= present[position];
        total += sums[position];
      }
    }
    return total;
  };

  const have = new Int32Array(values.length);
  const change = (id: number, step: number): void => {
    toggle(id, have[id], -1);
    have[id] += step;
    toggle(id, have[id], 1);
  };
  const answer: number[] = [];
  for (let i = 0; i < n; i++) {
    change(idAt[i], 1);
    if (i >= k) change(idAt[i - k], -1);
    if (i >= k - 1) answer.push(bestSum());
  }
  return answer;
}
