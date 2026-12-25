# Time: O(n log n)
# Space: O(n)
# Topic: Binary Search, Longest Increasing Subsequence
from bisect import bisect_right


class Solution:
    def longestObstacleCourseAtEachPosition(self, obstacles: list[int]) -> list[int]:
        # tails[k]: lowest last height of a course with k + 1 obstacles.
        tails, answer = [], []
        for height in obstacles:
            i = bisect_right(tails, height)
            tails[i:i + 1] = [height]
            answer.append(i + 1)
        return answer
