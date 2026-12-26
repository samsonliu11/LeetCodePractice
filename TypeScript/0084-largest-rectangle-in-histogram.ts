// Time: O(n)
// Space: O(n)
// Topic: Monotonic Stack
function largestRectangleArea(heights: number[]): number {
  // Bars of increasing height that may still extend to the right.
  const stack: number[] = [];
  let best = 0;
  for (let i = 0; i <= heights.length; i++) {
    const height = i < heights.length ? heights[i] : 0;
    while (stack.length > 0 && heights[stack[stack.length - 1]] >= height) {
      const top = heights[stack.pop() ?? 0];
      const left = stack.length > 0 ? stack[stack.length - 1] + 1 : 0;
      best = Math.max(best, top * (i - left));
    }
    stack.push(i);
  }
  return best;
}
