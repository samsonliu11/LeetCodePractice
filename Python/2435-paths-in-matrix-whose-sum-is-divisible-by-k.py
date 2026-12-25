# Time: O(m * n * k)
# Space: O(n * k)
# Topic: Dynamic Programming, Matrix, Counting
class Solution:
    def numberOfPaths(self, grid: list[list[int]], k: int) -> int:
        mod = 1_000_000_007
        # ways[c][r]: paths to column c of the current row whose sum has remainder r.
        ways = [[0] * k for _ in grid[0]]
        ways[0][0] = 1
        for row in grid:
            left = [0] * k
            for c, x in enumerate(row):
                joined = [(a + b) % mod for a, b in zip(ways[c], left)]
                shift = x % k
                left = ways[c] = joined[-shift:] + joined[:-shift] if shift else joined
        return ways[-1][0]
