# Time: O(n^2)
# Space: O(n)
# Topic: Dynamic Programming, Prefix Sum, Matrix
from itertools import accumulate


class Solution:
    def maximumScore(self, grid: list[list[int]]) -> int:
        n = len(grid)
        lowest = float("-inf")
        sums = [[0, *accumulate(column)] for column in zip(*grid)]
        # By black height of the last column: opened leaves its own white cells to a taller right
        # neighbor, settled may already include those next to its left one.
        settled = opened = [0] * (n + 1)
        for last, own in zip(sums, sums[1:]):
            base = max(settled)
            # The new column is taller and scores cells of the last one.
            rising = accumulate((a - b for a, b in zip(opened, last)), max, initial=lowest)
            next_opened = [max(base, best + s) for best, s in zip(rising, last)]
            # The last column was taller, so cells of the new one score.
            falling = list(accumulate((a + b for a, b in zip(reversed(settled), reversed(own))), max))[::-1]
            settled = [max(a, best - s) for a, best, s in zip(next_opened, falling, own)]
            opened = next_opened
        return max(settled)
