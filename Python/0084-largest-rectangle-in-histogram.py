# Time: O(n)
# Space: O(n)
# Topic: Monotonic Stack


class Solution:
    def largestRectangleArea(self, heights: list[int]) -> int:
        rising = []
        best = 0
        # The trailing 0 pops every remaining bar.
        for i, height in enumerate(heights + [0]):
            while rising and heights[rising[-1]] >= height:
                bar = heights[rising.pop()]
                width = i - rising[-1] - 1 if rising else i
                best = max(best, bar * width)
            rising.append(i)
        return best
