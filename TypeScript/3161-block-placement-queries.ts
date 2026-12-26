// Time: O((q + X) log X) for coordinates up to X
// Space: O(q + X)
// Topic: Union-Find, Fenwick Tree, Offline Queries
function getResults(queries: number[][]): boolean[] {
  const limit = queries.reduce((most, query) => Math.max(most, query[1]), 0) + 1;
  // Backwards in time obstacles only disappear, so gaps only grow.
  const obstacle = new Uint8Array(limit + 1);
  obstacle[0] = obstacle[limit] = 1;
  for (const [type, x] of queries) if (type === 1) obstacle[x] = 1;

  const previous = new Int32Array(limit + 1);
  const next = new Int32Array(limit + 1);
  // floor[x] leads to the closest remaining obstacle at or before x.
  const floor = new Int32Array(limit + 1);
  const widest = new Int32Array(limit + 1);
  const widen = (x: number, gap: number): void => {
    for (; x <= limit; x += x & -x) widest[x] = Math.max(widest[x], gap);
  };
  for (let x = 1, last = 0; x <= limit; x++) {
    if (obstacle[x]) {
      previous[x] = last;
      next[last] = x;
      widen(x, x - last);
      last = x;
    }
    floor[x] = last;
  }
  const find = (x: number): number => {
    while (floor[x] !== x) x = floor[x] = floor[floor[x]];
    return x;
  };

  const results: boolean[] = [];
  for (let i = queries.length - 1; i >= 0; i--) {
    const [type, x, size] = queries[i];
    if (type === 1) {
      const [before, after] = [previous[x], next[x]];
      previous[after] = before;
      next[before] = after;
      floor[x] = before;
      widen(after, after - before);
      continue;
    }
    // Either the open gap that ends at x or a complete gap before it.
    let widestGap = x - find(x);
    for (let at = x; at > 0; at -= at & -at) widestGap = Math.max(widestGap, widest[at]);
    results.push(widestGap >= size);
  }
  return results.reverse();
}
