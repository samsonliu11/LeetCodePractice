// Time: O(s * 3^s) for s slots
// Space: O(3^s)
// Topic: Dynamic Programming, Bitmask
function maximumANDSum(nums: number[], numSlots: number): number {
  const states = 3 ** numSlots;
  // State digits in base 3 are the numbers in each slot; their sum tells which number comes next.
  const best = new Int32Array(states);
  const placed = new Uint8Array(states);
  let answer = 0;
  for (let state = 1; state < states; state++) {
    placed[state] = placed[Math.floor(state / 3)] + (state % 3);
    if (placed[state] > nums.length) continue;
    const value = nums[placed[state] - 1];
    for (let slot = 1, unit = 1; slot <= numSlots; slot++, unit *= 3) {
      if (Math.floor(state / unit) % 3 > 0) best[state] = Math.max(best[state], best[state - unit] + (value & slot));
    }
    if (placed[state] === nums.length) answer = Math.max(answer, best[state]);
  }
  return answer;
}
