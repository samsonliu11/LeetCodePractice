// Time: O(m * n)
// Space: O(n)
// Topic: Monotonic Stack, Matrix, Dynamic Programming
function maximalRectangle(matrix: string[][]): number {
  const cols = matrix[0].length;
  // Consecutive ones above and including the current row; the extra column of height 0 ends all bars.
  const heights = new Array<number>(cols + 1).fill(0);
  let best = 0;
  for (const row of matrix) {
    const stack: number[] = [];
    for (let j = 0; j <= cols; j++) {
      heights[j] = row[j] === "1" ? heights[j] + 1 : 0;
      while (stack.length > 0 && heights[stack[stack.length - 1]] >= heights[j]) {
        const height = heights[stack.pop() ?? 0];
        const left = stack.length > 0 ? stack[stack.length - 1] + 1 : 0;
        best = Math.max(best, height * (j - left));
      }
      stack.push(j);
    }
  }
  return best;
}
