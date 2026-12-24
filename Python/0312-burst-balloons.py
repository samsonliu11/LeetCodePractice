# Time: O(n^3)
# Space: O(n^2)
# Topic: Dynamic Programming, Interval DP
class Solution:
    def maxCoins(self, nums: list[int]) -> int:
        values = [1, *nums, 1]
        n = len(values)
        # best(i, j) bursts everything strictly between i and j; the last balloon k splits it.
        # Rows and columns are stored separately so that both factors are contiguous slices.
        rows = [[0] * n for _ in range(n)]
        cols = [[0] * n for _ in range(n)]
        for i in range(n - 3, -1, -1):
            row = rows[i]
            for j in range(i + 2, n):
                frame = values[i] * values[j]
                row[j] = cols[j][i] = max(
                    left + right + frame * last
                    for left, right, last in zip(row[i + 1:j], cols[j][i + 1:j], values[i + 1:j])
                )
        return rows[0][-1]
