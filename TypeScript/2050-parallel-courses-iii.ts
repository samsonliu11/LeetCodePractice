// Time: O(n + E)
// Space: O(n + E)
// Topic: Dynamic Programming, Graph, Topological Sort
function minimumTime(n: number, relations: number[][], time: number[]): number {
  const next: number[][] = Array.from({ length: n }, () => []);
  const incoming = new Int32Array(n);
  for (const [before, after] of relations) {
    next[before - 1].push(after - 1);
    incoming[after - 1]++;
  }
  const start = new Array<number>(n).fill(0);
  const order: number[] = [];
  for (let course = 0; course < n; course++) if (incoming[course] === 0) order.push(course);
  let finish = 0;
  for (let head = 0; head < order.length; head++) {
    const course = order[head];
    const end = start[course] + time[course];
    finish = Math.max(finish, end);
    for (const target of next[course]) {
      start[target] = Math.max(start[target], end);
      if (--incoming[target] === 0) order.push(target);
    }
  }
  return finish;
}
