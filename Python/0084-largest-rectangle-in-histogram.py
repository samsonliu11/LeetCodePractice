# Time:  O(n)
# Space: O(n)
# Topic: Monotonic Stack


class Solution:
    def largestRectangleArea(self, heights: list[int]) -> int:
        stack = []  # indices of bars with non-decreasing heights
        best = 0
        for i, height in enumerate(heights + [0]):
            while stack and heights[stack[-1]] >= height:
                bar = heights[stack.pop()]
                width = i - stack[-1] - 1 if stack else i
                best = max(best, bar * width)
            stack.append(i)
        return best
