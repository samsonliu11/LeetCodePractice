// Time: O(n log n)
// Space: O(n)
// Topic: Greedy, Fenwick Tree, Queue
function minInteger(num: string, k: number): string {
  const n = num.length;
  const places: number[][] = Array.from({ length: 10 }, () => []);
  for (let i = 0; i < n; i++) places[Number(num[i])].push(i);
  const used = new Array<number>(10).fill(0);

  // Counts the digits already moved to the front, by original position.
  const fenwick = new Int32Array(n + 1);
  const movedBefore = (position: number): number => {
    let total = 0;
    for (let i = position; i > 0; i -= i & -i) total += fenwick[i];
    return total;
  };

  let result = "";
  for (let length = 0; length < n; length++) {
    for (let digit = 0; digit < 10; digit++) {
      const position = places[digit][used[digit]];
      if (position === undefined) continue;
      // Digits taken from the left no longer have to be passed.
      const swaps = position - movedBefore(position);
      if (swaps > k) continue;
      k -= swaps;
      used[digit]++;
      result += digit;
      for (let i = position + 1; i <= n; i += i & -i) fenwick[i]++;
      break;
    }
  }
  return result;
}
