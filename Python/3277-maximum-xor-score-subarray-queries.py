# Time: O(n^2 + q)
# Space: O(n + q)
# Topic: Dynamic Programming, Bit Manipulation, Offline Queries
from operator import xor


class Solution:
    def maximumSubarrayXor(self, nums: list[int], queries: list[list[int]]) -> list[int]:
        asked = [[] for _ in nums]
        for i, (l, r) in enumerate(queries):
            asked[r - l].append((i, l))
        answer = [0] * len(queries)
        # By start: the score of the subarray of the current width and the best score inside it.
        score = best = nums
        for group in asked:
            for i, l in group:
                answer[i] = best[l]
            score = list(map(xor, score, score[1:]))
            best = list(map(max, score, best, best[1:]))
        return answer
