// Time: O(3^n)
// Space: O(2^n)
// Topic: Dynamic Programming, Bitmask, Graph
function minNumberOfSemesters(n: number, relations: number[][], k: number): number {
  const required = new Array<number>(n).fill(0);
  for (const [before, after] of relations) required[after - 1] |= 1 << (before - 1);

  const full = (1 << n) - 1;
  const bitCount = new Uint8Array(full + 1);
  for (let mask = 1; mask <= full; mask++) bitCount[mask] = bitCount[mask >> 1] + (mask & 1);
  // semesters[mask] is the least number of semesters after which exactly the courses of mask are done.
  const semesters = new Uint8Array(full + 1).fill(n + 1);
  semesters[0] = 0;
  for (let done = 0; done < full; done++) {
    if (semesters[done] > n) continue;
    let open = 0;
    for (let course = 0; course < n; course++) if ((required[course] & ~done) === 0) open |= 1 << course;
    open &= ~done;
    const after = semesters[done] + 1;
    if (bitCount[open] <= k) {
      semesters[done | open] = Math.min(semesters[done | open], after);
      continue;
    }
    // A full semester is never worse than one with free places.
    for (let taken = open; taken > 0; taken = (taken - 1) & open) {
      if (bitCount[taken] === k && after < semesters[done | taken]) semesters[done | taken] = after;
    }
  }
  return semesters[full];
}
