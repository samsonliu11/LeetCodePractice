// Time: O((n + q) log(n + q))
// Space: O(n + q)
// Topic: Union-Find, Sorting, Binary Search, Offline Queries
function minInterval(intervals: number[][], queries: number[]): number[] {
  const order = queries.map((_, i) => i).sort((a, b) => queries[a] - queries[b]);
  const points = order.map((i) => queries[i]);
  const answer = new Array<number>(queries.length).fill(-1);

  // next[i] leads to the first unanswered query at or after position i.
  const next = Array.from({ length: points.length + 1 }, (_, i) => i);
  const find = (i: number): number => {
    while (next[i] !== i) i = next[i] = next[next[i]];
    return i;
  };

  // By increasing size, the first interval to cover a query is its answer.
  for (const [left, right] of [...intervals].sort((a, b) => a[1] - a[0] - (b[1] - b[0]))) {
    let low = 0;
    let high = points.length;
    while (low < high) {
      const middle = (low + high) >> 1;
      if (points[middle] < left) low = middle + 1;
      else high = middle;
    }
    for (let i = find(low); i < points.length && points[i] <= right; i = find(i)) {
      answer[order[i]] = right - left + 1;
      next[i] = i + 1;
    }
  }
  return answer;
}
