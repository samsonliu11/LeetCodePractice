// Time: O(2^r + n * z) for r requests and z balanced selections
// Space: O(n + r)
// Topic: Backtracking, Bitmask
function maximumRequests(n: number, requests: number[][]): number {
  const balance = new Array<number>(n).fill(0);
  let unbalanced = 0;
  const move = (building: number, change: number): void => {
    if (balance[building] === 0) unbalanced++;
    balance[building] += change;
    if (balance[building] === 0) unbalanced--;
  };
  let best = 0;
  const choose = (i: number, chosen: number): void => {
    if (chosen + requests.length - i <= best) return;
    if (i === requests.length) {
      if (unbalanced === 0) best = chosen;
      return;
    }
    const [from, to] = requests[i];
    move(from, -1);
    move(to, 1);
    choose(i + 1, chosen + 1);
    move(to, -1);
    move(from, 1);
    choose(i + 1, chosen);
  };
  choose(0, 0);
  return best;
}
